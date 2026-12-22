// H.264 + stereo AAC MP4 writer for the MORPH renderer, using AVFoundation.
// Video frames arrive as BGRA, top row first. The whole score is handed
// over up front and fed alongside the video so the writer can interleave.
#import <AVFoundation/AVFoundation.h>
#import <CoreMedia/CoreMedia.h>
#import <CoreVideo/CoreVideo.h>

static AVAssetWriter *writer;
static AVAssetWriterInput *videoIn, *audioIn;
static AVAssetWriterInputPixelBufferAdaptor *adaptor;
static CMAudioFormatDescriptionRef audioFormat;
static const float *music;
static long musicFrames, musicPos;
static int rate, width, height;

static void complain(NSString *what)
{
    fprintf(stderr, "%s: %s\n", what.UTF8String,
            writer.error ? writer.error.localizedDescription.UTF8String : "unbekannter Fehler");
}

int writer_open(const char *path, int w, int h, int fps, int bitrate)
{
    @autoreleasepool {
        width = w; height = h; rate = fps;
        NSURL *url = [NSURL fileURLWithPath:[NSString stringWithUTF8String:path]];
        [[NSFileManager defaultManager] removeItemAtURL:url error:nil];
        NSError *error = nil;
        writer = [AVAssetWriter assetWriterWithURL:url fileType:AVFileTypeMPEG4 error:&error];
        if (!writer) { fprintf(stderr, "%s\n", error.localizedDescription.UTF8String); return 0; }

        NSDictionary *video = @{
            AVVideoCodecKey: AVVideoCodecTypeH264,
            AVVideoWidthKey: @(w),
            AVVideoHeightKey: @(h),
            AVVideoCompressionPropertiesKey: @{
                AVVideoAverageBitRateKey: @(bitrate),
                AVVideoProfileLevelKey: AVVideoProfileLevelH264HighAutoLevel,
                AVVideoMaxKeyFrameIntervalKey: @(fps),
                AVVideoAllowFrameReorderingKey: @YES,
            },
        };
        videoIn = [AVAssetWriterInput assetWriterInputWithMediaType:AVMediaTypeVideo outputSettings:video];
        videoIn.expectsMediaDataInRealTime = NO;
        adaptor = [AVAssetWriterInputPixelBufferAdaptor
            assetWriterInputPixelBufferAdaptorWithAssetWriterInput:videoIn
            sourcePixelBufferAttributes:@{
                (id)kCVPixelBufferPixelFormatTypeKey: @(kCVPixelFormatType_32BGRA),
                (id)kCVPixelBufferWidthKey: @(w),
                (id)kCVPixelBufferHeightKey: @(h),
            }];

        AudioChannelLayout layout = {0};
        layout.mChannelLayoutTag = kAudioChannelLayoutTag_Stereo;
        NSDictionary *audio = @{
            AVFormatIDKey: @(kAudioFormatMPEG4AAC),
            AVSampleRateKey: @48000,
            AVNumberOfChannelsKey: @2,
            AVEncoderBitRateKey: @256000,
            AVChannelLayoutKey: [NSData dataWithBytes:&layout length:sizeof layout],
        };
        audioIn = [AVAssetWriterInput assetWriterInputWithMediaType:AVMediaTypeAudio outputSettings:audio];
        audioIn.expectsMediaDataInRealTime = NO;

        if (![writer canAddInput:videoIn] || ![writer canAddInput:audioIn]) { complain(@"Eingänge"); return 0; }
        [writer addInput:videoIn];
        [writer addInput:audioIn];

        AudioStreamBasicDescription pcm = {0};
        pcm.mSampleRate = 48000;
        pcm.mFormatID = kAudioFormatLinearPCM;
        pcm.mFormatFlags = kAudioFormatFlagIsFloat | kAudioFormatFlagIsPacked;
        pcm.mBytesPerPacket = 8;
        pcm.mFramesPerPacket = 1;
        pcm.mBytesPerFrame = 8;
        pcm.mChannelsPerFrame = 2;
        pcm.mBitsPerChannel = 32;
        if (CMAudioFormatDescriptionCreate(kCFAllocatorDefault, &pcm, sizeof layout, &layout,
                                           0, NULL, NULL, &audioFormat) != noErr) {
            fprintf(stderr, "Audioformat nicht verfügbar\n");
            return 0;
        }
        if (![writer startWriting]) { complain(@"Start"); return 0; }
        [writer startSessionAtSourceTime:kCMTimeZero];
        return 1;
    }
}

void writer_audio(const float *stereo, long frames)
{
    music = stereo;
    musicFrames = frames;
    musicPos = 0;
}

// Append one block of the score. Returns 0 when there is nothing left.
static int feedAudio(void)
{
    if (musicPos >= musicFrames) return 0;
    long n = musicFrames - musicPos;
    if (n > 4096) n = 4096;
    size_t bytes = (size_t)n * 8;
    CMBlockBufferRef block = NULL;
    if (CMBlockBufferCreateWithMemoryBlock(kCFAllocatorDefault, NULL, bytes, kCFAllocatorDefault,
                                           NULL, 0, bytes, kCMBlockBufferAssureMemoryNowFlag, &block) != noErr)
        return 0;
    CMBlockBufferReplaceDataBytes(music + 2 * musicPos, block, 0, bytes);
    CMSampleBufferRef sample = NULL;
    OSStatus status = CMAudioSampleBufferCreateWithPacketDescriptions(
        kCFAllocatorDefault, block, true, NULL, NULL, audioFormat, n,
        CMTimeMake(musicPos, 48000), NULL, &sample);
    CFRelease(block);
    if (status != noErr) return 0;
    BOOL ok = [audioIn appendSampleBuffer:sample];
    CFRelease(sample);
    if (!ok) { complain(@"Audio"); musicPos = musicFrames; return 0; }
    musicPos += n;
    if (musicPos >= musicFrames) [audioIn markAsFinished];
    return 1;
}

int writer_video(const void *bgra, long index)
{
    @autoreleasepool {
        // Keep the score about a second ahead of the pictures.
        long ahead = (long)((index + 1.0) / rate * 48000) + 48000;
        for (;;) {
            if (writer.status == AVAssetWriterStatusFailed) { complain(@"Video"); return 0; }
            while (musicPos < musicFrames && musicPos < ahead && audioIn.readyForMoreMediaData)
                if (!feedAudio()) break;
            if (videoIn.readyForMoreMediaData) break;
            if (musicPos < musicFrames && audioIn.readyForMoreMediaData) { feedAudio(); continue; }
            [NSThread sleepForTimeInterval:0.001];
        }
        CVPixelBufferRef buffer = NULL;
        if (CVPixelBufferPoolCreatePixelBuffer(NULL, adaptor.pixelBufferPool, &buffer) != kCVReturnSuccess) {
            fprintf(stderr, "Kein Bildpuffer\n");
            return 0;
        }
        CVPixelBufferLockBaseAddress(buffer, 0);
        uint8_t *dst = CVPixelBufferGetBaseAddress(buffer);
        size_t stride = CVPixelBufferGetBytesPerRow(buffer);
        const uint8_t *src = bgra;
        for (int y = 0; y < height; y++) memcpy(dst + y * stride, src + (size_t)y * width * 4, (size_t)width * 4);
        CVPixelBufferUnlockBaseAddress(buffer, 0);
        BOOL ok = [adaptor appendPixelBuffer:buffer withPresentationTime:CMTimeMake(index, rate)];
        CVPixelBufferRelease(buffer);
        if (!ok) { complain(@"Video"); return 0; }
        return 1;
    }
}

int writer_close(void)
{
    @autoreleasepool {
        [videoIn markAsFinished];
        while (musicPos < musicFrames) {
            if (writer.status == AVAssetWriterStatusFailed) break;
            if (audioIn.readyForMoreMediaData) feedAudio();
            else [NSThread sleepForTimeInterval:0.001];
        }
        dispatch_semaphore_t done = dispatch_semaphore_create(0);
        [writer finishWritingWithCompletionHandler:^{ dispatch_semaphore_signal(done); }];
        dispatch_semaphore_wait(done, DISPATCH_TIME_FOREVER);
        if (writer.status != AVAssetWriterStatusCompleted) { complain(@"Abschluss"); return 0; }
        return 1;
    }
}
