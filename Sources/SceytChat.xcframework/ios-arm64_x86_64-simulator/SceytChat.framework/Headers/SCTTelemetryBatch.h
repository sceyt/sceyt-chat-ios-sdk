//
//  SCTTelemetryBatch.h
//  SceytChat
//
//  Copyright © 2026 Sceyt LLC. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "SCTTypes.h"

@class SCTTelemetryClientContext;
@class SCTStatsSampleBlock;
@class SCTStatColumn;

NS_ASSUME_NONNULL_BEGIN

/// WebRTC stats samples from one join attempt, sent with `-[SCTChatClient sendCallTelemetry:completion:]`.
/// Aim for about 16 KB or less per batch; a batch of 32,768 bytes or more fails without being sent.
/// Keep the batch until it is acknowledged. On a retry, reuse the batch id and contents and
/// increase only `sendCount`. The SDK sets the send time.
NS_SWIFT_NAME(TelemetryBatch)
@interface SCTTelemetryBatch : NSObject

/// Client UUID; the server dedupes resends by it.
@property (nonatomic, readonly, nonnull) NSString *batchId;
@property (nonatomic, readonly, nonnull) NSString *callId;
/// Nil until the server has assigned a session (a failed join).
@property (nonatomic, readonly, nullable) NSString *callSessionId;
/// Client UUID, created when the join attempt starts.
@property (nonatomic, readonly, nonnull) NSString *joinAttemptId;
/// The stats batch number within the join attempt, from 0.
@property (nonatomic, readonly) uint32_t seq;
/// Device wall clock when the join attempt started, in milliseconds since 1970.
@property (nonatomic, readonly) int64_t attemptStartedAtMs;
/// 1 on the first send.
@property (nonatomic, readonly) uint32_t sendCount;
/// Set only in batch `seq` 0.
@property (nonatomic, readonly, nullable) SCTTelemetryClientContext *context;
@property (nonatomic, readonly, nonnull) NSArray<SCTStatsSampleBlock *> *samples;

- (instancetype)initWithBatchId:(nonnull NSString *)batchId
                         callId:(nonnull NSString *)callId
                  callSessionId:(nullable NSString *)callSessionId
                  joinAttemptId:(nonnull NSString *)joinAttemptId
                            seq:(uint32_t)seq
             attemptStartedAtMs:(int64_t)attemptStartedAtMs
                      sendCount:(uint32_t)sendCount
                        context:(nullable SCTTelemetryClientContext *)context
                        samples:(nonnull NSArray<SCTStatsSampleBlock *> *)samples NS_DESIGNATED_INITIALIZER;

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

@end

/// The client at the start of the join attempt.
NS_SWIFT_NAME(TelemetryBatch.ClientContext)
@interface SCTTelemetryClientContext : NSObject

/// e.g. "sceyt-call-ios".
@property (nonatomic, readonly, nonnull) NSString *sdkName;
@property (nonatomic, readonly, nonnull) NSString *sdkVersion;
@property (nonatomic, readonly) SCTClientPlatform platform;
@property (nonatomic, readonly, nonnull) NSString *osName;
@property (nonatomic, readonly, nonnull) NSString *osVersion;
/// The selected microphone's label or route; nil when unused or unknown.
@property (nonatomic, readonly, nullable) NSString *microphone;
/// The selected speaker's label or route, e.g. "AirPods" or "bluetooth"; nil when unused or unknown.
@property (nonatomic, readonly, nullable) NSString *speaker;
/// The selected camera's label; nil when unused or unknown.
@property (nonatomic, readonly, nullable) NSString *camera;
@property (nonatomic, readonly) SCTNetworkType networkType;
/// e.g. "4g" or "5g", when known.
@property (nonatomic, readonly, nullable) NSString *cellularGeneration;
/// The version of the app embedding the SDK.
@property (nonatomic, readonly, nonnull) NSString *appVersion;

- (instancetype)initWithSdkName:(nonnull NSString *)sdkName
                     sdkVersion:(nonnull NSString *)sdkVersion
                       platform:(SCTClientPlatform)platform
                         osName:(nonnull NSString *)osName
                      osVersion:(nonnull NSString *)osVersion
                     microphone:(nullable NSString *)microphone
                        speaker:(nullable NSString *)speaker
                         camera:(nullable NSString *)camera
                    networkType:(SCTNetworkType)networkType
             cellularGeneration:(nullable NSString *)cellularGeneration
                     appVersion:(nonnull NSString *)appVersion NS_DESIGNATED_INITIALIZER;

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

@end

/// Consecutive samples (about 1 s apart) of one stream, or of the selected path, of one connection,
/// stored column by column. Every column has one value per sample.
NS_SWIFT_NAME(TelemetryBatch.StatsSampleBlock)
@interface SCTStatsSampleBlock : NSObject

@property (nonatomic, readonly, nonnull) NSString *connectionId;
/// The WebRTC stats object's id within this peer connection.
@property (nonatomic, readonly, nonnull) NSString *statsObjectId;
@property (nonatomic, readonly) SCTStreamKind stream;
/// Inbound streams: the sender; nil for outbound streams.
@property (nonatomic, readonly, nullable) NSString *remoteParticipant;
@property (nonatomic, readonly, nullable) NSString *mid;
/// The first sample's offset from the batch's `attemptStartedAtMs`, in milliseconds.
@property (nonatomic, readonly) uint64_t firstOffsetMs;
/// The gap before each following sample, in milliseconds (uint32 values).
@property (nonatomic, readonly, nonnull) NSArray<NSNumber *> *intervalMs;
@property (nonatomic, readonly, nonnull) NSArray<SCTStatColumn *> *columns;

- (instancetype)initWithConnectionId:(nonnull NSString *)connectionId
                       statsObjectId:(nonnull NSString *)statsObjectId
                              stream:(SCTStreamKind)stream
                   remoteParticipant:(nullable NSString *)remoteParticipant
                                 mid:(nullable NSString *)mid
                       firstOffsetMs:(uint64_t)firstOffsetMs
                          intervalMs:(nonnull NSArray<NSNumber *> *)intervalMs
                             columns:(nonnull NSArray<SCTStatColumn *> *)columns NS_DESIGNATED_INITIALIZER;

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

@end

/// One stats field over the samples of a block.
NS_SWIFT_NAME(TelemetryBatch.StatColumn)
@interface SCTStatColumn : NSObject

@property (nonatomic, readonly) SCTStatField field;
/// int64 values. The first known value is absolute; later known values are differences from the
/// last known value. A missing slot carries 0 and leaves that baseline intact.
@property (nonatomic, readonly, nonnull) NSArray<NSNumber *> *deltas;
/// Zero-based indexes of the missing slots in `deltas` (uint32 values).
@property (nonatomic, readonly, nonnull) NSArray<NSNumber *> *missing;

- (instancetype)initWithField:(SCTStatField)field
                       deltas:(nonnull NSArray<NSNumber *> *)deltas
                      missing:(nonnull NSArray<NSNumber *> *)missing NS_DESIGNATED_INITIALIZER;

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

@end

NS_ASSUME_NONNULL_END
