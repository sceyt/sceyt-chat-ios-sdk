//
//  SCTCallDiagnosticsBatch.h
//  SceytChat
//
//  Copyright © 2026 Sceyt LLC. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "SCTTypes.h"

@class SCTTelemetryClientContext;
@class SCTCallDiagnosticEvent;
@class SCTCallDiagnosticOutcome;
@class SCTCallDiagnosticErrorInfo;
@class SCTCallDiagnosticPayload;
@class SCTCallDiagnosticLogLine;
@class SCTCallDiagnosticLogSettings;

NS_ASSUME_NONNULL_BEGIN

/// Structured call events and diagnostic log lines from one join attempt, sent with
/// `-[SCTChatClient sendCallDiagnostics:completion:]`. Events and log lines can go together or
/// alone. A batch of 32,768 bytes or more fails without being sent.
/// Each send is one attempt: keep the batch until it is acknowledged, and on a retry reuse the
/// batch id and contents and increase only `sendCount`. The SDK sets the send time.
NS_SWIFT_NAME(CallDiagnosticsBatch)
@interface SCTCallDiagnosticsBatch : NSObject

/// Client UUID, fresh per batch and reused on retry; the server dedupes resends by it.
@property (nonatomic, readonly, nonnull) NSString *batchId;
@property (nonatomic, readonly, nonnull) NSString *callId;
/// Nil until the server has assigned a session.
@property (nonatomic, readonly, nullable) NSString *callSessionId;
/// The same id as this join attempt's stats uploads.
@property (nonatomic, readonly, nonnull) NSString *joinAttemptId;
/// The diagnostics batch number within the join attempt, from 0.
@property (nonatomic, readonly) uint32_t seq;
/// Device wall clock when the join attempt started, in milliseconds since 1970.
@property (nonatomic, readonly) int64_t attemptStartedAtMs;
/// 1 on the first send.
@property (nonatomic, readonly) uint32_t sendCount;
/// Set only in diagnostics batch `seq` 0.
@property (nonatomic, readonly, nullable) SCTTelemetryClientContext *context;
@property (nonatomic, readonly, nonnull) NSArray<SCTCallDiagnosticEvent *> *events;
@property (nonatomic, readonly, nonnull) NSArray<SCTCallDiagnosticLogLine *> *logLines;
/// The effective log settings; set only in diagnostics batch `seq` 0.
@property (nonatomic, readonly, nullable) SCTCallDiagnosticLogSettings *logSettings;

- (instancetype)initWithBatchId:(nonnull NSString *)batchId
                         callId:(nonnull NSString *)callId
                  callSessionId:(nullable NSString *)callSessionId
                  joinAttemptId:(nonnull NSString *)joinAttemptId
                            seq:(uint32_t)seq
             attemptStartedAtMs:(int64_t)attemptStartedAtMs
                      sendCount:(uint32_t)sendCount
                        context:(nullable SCTTelemetryClientContext *)context
                         events:(nonnull NSArray<SCTCallDiagnosticEvent *> *)events
                       logLines:(nonnull NSArray<SCTCallDiagnosticLogLine *> *)logLines
                    logSettings:(nullable SCTCallDiagnosticLogSettings *)logSettings NS_DESIGNATED_INITIALIZER;

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

@end

/// The log policy supplied by the server, subject to the SDK opt-out.
NS_SWIFT_NAME(CallDiagnosticsBatch.LogSettings)
@interface SCTCallDiagnosticLogSettings : NSObject

@property (nonatomic, readonly) BOOL debugMode;
/// The minimum severity in debug mode.
@property (nonatomic, readonly) SCTTelemetryLevel logLevel;

- (instancetype)initWithDebugMode:(BOOL)debugMode
                         logLevel:(SCTTelemetryLevel)logLevel NS_DESIGNATED_INITIALIZER;

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

@end

/// Something that happened in the join attempt. The event id is (join attempt id, `seq`).
NS_SWIFT_NAME(CallDiagnosticsBatch.Event)
@interface SCTCallDiagnosticEvent : NSObject

/// Per join attempt, from 0, with no gaps unless events were dropped.
@property (nonatomic, readonly) uint32_t seq;
/// Since the batch's `attemptStartedAtMs`, on the device clock.
@property (nonatomic, readonly) uint64_t offsetMs;
@property (nonatomic, readonly) SCTCallEventName name;
@property (nonatomic, readonly) SCTTelemetryLevel level;
/// The same UUID as the stats; nil for a call-wide event.
@property (nonatomic, readonly, nullable) NSString *connectionId;
/// The signal request id, when the event is about a signal.
@property (nonatomic, readonly, nullable) NSString *requestId;
/// Set for actions with several steps.
@property (nonatomic, readonly, nullable) SCTCallDiagnosticOutcome *outcome;
/// One of the `SCTCallDiagnosticPayload` subclasses, or nil.
@property (nonatomic, readonly, nullable) SCTCallDiagnosticPayload *payload;

- (instancetype)initWithSeq:(uint32_t)seq
                   offsetMs:(uint64_t)offsetMs
                       name:(SCTCallEventName)name
                      level:(SCTTelemetryLevel)level
               connectionId:(nullable NSString *)connectionId
                  requestId:(nullable NSString *)requestId
                    outcome:(nullable SCTCallDiagnosticOutcome *)outcome
                    payload:(nullable SCTCallDiagnosticPayload *)payload NS_DESIGNATED_INITIALIZER;

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

@end

NS_SWIFT_NAME(CallDiagnosticsBatch.Outcome)
@interface SCTCallDiagnosticOutcome : NSObject

@property (nonatomic, readonly) SCTCallOutcomeStatus status;
/// From the attempt to this result.
@property (nonatomic, readonly) uint32_t durationMs;
/// The retry number, from 1.
@property (nonatomic, readonly) uint32_t attempt;
@property (nonatomic, readonly, nullable) SCTCallDiagnosticErrorInfo *error;

- (instancetype)initWithStatus:(SCTCallOutcomeStatus)status
                    durationMs:(uint32_t)durationMs
                       attempt:(uint32_t)attempt
                         error:(nullable SCTCallDiagnosticErrorInfo *)error NS_DESIGNATED_INITIALIZER;

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

@end

NS_SWIFT_NAME(CallDiagnosticsBatch.ErrorInfo)
@interface SCTCallDiagnosticErrorInfo : NSObject

/// From the shared error catalog.
@property (nonatomic, readonly) uint32_t code;
/// Short and redacted.
@property (nonatomic, readonly, nullable) NSString *message;
/// YES when the error ended the join attempt.
@property (nonatomic, readonly) BOOL terminal;

- (instancetype)initWithCode:(uint32_t)code
                     message:(nullable NSString *)message
                    terminal:(BOOL)terminal NS_DESIGNATED_INITIALIZER;

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

@end

/// A free-text SDK log line, redacted on the device. Sent only in debug mode, or for the last
/// 5 minutes (warning and up) of a failed join attempt.
NS_SWIFT_NAME(CallDiagnosticsBatch.LogLine)
@interface SCTCallDiagnosticLogLine : NSObject

/// Since the batch's `attemptStartedAtMs`, on the device clock.
@property (nonatomic, readonly) uint64_t offsetMs;
@property (nonatomic, readonly) SCTTelemetryLevel level;
/// The component that produced the line, e.g. "ice".
@property (nonatomic, readonly, nullable) NSString *module;
/// A client-defined log key, e.g. "restart_requested".
@property (nonatomic, readonly, nullable) NSString *key;
/// A stable message id; 0 if the line has none.
@property (nonatomic, readonly) uint32_t code;
@property (nonatomic, readonly, nullable) NSString *message;
/// The number of identical lines collapsed into this one.
@property (nonatomic, readonly) uint32_t repeatCount;
/// The same UUID as the stats; nil for a call-wide log line.
@property (nonatomic, readonly, nullable) NSString *connectionId;

- (instancetype)initWithOffsetMs:(uint64_t)offsetMs
                           level:(SCTTelemetryLevel)level
                          module:(nullable NSString *)module
                             key:(nullable NSString *)key
                            code:(uint32_t)code
                         message:(nullable NSString *)message
                     repeatCount:(uint32_t)repeatCount
                    connectionId:(nullable NSString *)connectionId NS_DESIGNATED_INITIALIZER;

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

@end

//MARK: - Event payloads

/// The base of an event payload. Use one of its subclasses; an instance of this class itself
/// sends no payload.
NS_SWIFT_NAME(CallDiagnosticsBatch.Payload)
@interface SCTCallDiagnosticPayload : NSObject
@end

NS_SWIFT_NAME(CallDiagnosticsBatch.SignalInfo)
@interface SCTCallDiagnosticSignalInfo : SCTCallDiagnosticPayload

@property (nonatomic, readonly) SCTSignalEvent event;
/// The other participant, when the signal is to or from one.
@property (nonatomic, readonly, nullable) NSString *peer;

- (instancetype)initWithEvent:(SCTSignalEvent)event
                         peer:(nullable NSString *)peer NS_DESIGNATED_INITIALIZER;

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

@end

NS_SWIFT_NAME(CallDiagnosticsBatch.StateChange)
@interface SCTCallDiagnosticStateChange : SCTCallDiagnosticPayload

@property (nonatomic, readonly, nullable) NSString *from;
@property (nonatomic, readonly, nullable) NSString *to;
/// The participant that caused it, when known.
@property (nonatomic, readonly, nullable) NSString *changedBy;

- (instancetype)initWithFrom:(nullable NSString *)from
                          to:(nullable NSString *)to
                   changedBy:(nullable NSString *)changedBy NS_DESIGNATED_INITIALIZER;

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

@end

NS_SWIFT_NAME(CallDiagnosticsBatch.ConnectionInfo)
@interface SCTCallDiagnosticConnectionInfo : SCTCallDiagnosticPayload

@property (nonatomic, readonly) SCTMediaFlow mediaFlow;
/// P2P: the other participant; SFU: nil.
@property (nonatomic, readonly, nullable) NSString *remoteParticipant;
/// "all" or "relay".
@property (nonatomic, readonly, nullable) NSString *iceTransportPolicy;
@property (nonatomic, readonly) uint32_t iceServerCount;
/// e.g. "stun", "turn-udp", "turn-tcp", "turns-443".
@property (nonatomic, readonly, nonnull) NSArray<NSString *> *iceServerKinds;

- (instancetype)initWithMediaFlow:(SCTMediaFlow)mediaFlow
                remoteParticipant:(nullable NSString *)remoteParticipant
               iceTransportPolicy:(nullable NSString *)iceTransportPolicy
                   iceServerCount:(uint32_t)iceServerCount
                   iceServerKinds:(nonnull NSArray<NSString *> *)iceServerKinds NS_DESIGNATED_INITIALIZER;

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

@end

/// The ICE candidate pair media is using. Keep only the public addresses of server-reflexive
/// and relay candidates; reduce host addresses to their kind.
NS_SWIFT_NAME(CallDiagnosticsBatch.SelectedPath)
@interface SCTCallDiagnosticSelectedPath : SCTCallDiagnosticPayload

@property (nonatomic, readonly) SCTCallCandidateType localType;
@property (nonatomic, readonly) SCTCallCandidateType remoteType;
/// "udp" or "tcp".
@property (nonatomic, readonly, nullable) NSString *protocol;
/// "udp", "tcp" or "tls", for relay candidates.
@property (nonatomic, readonly, nullable) NSString *relayProtocol;
/// From the local candidate.
@property (nonatomic, readonly) SCTNetworkType networkType;
@property (nonatomic, readonly) BOOL vpn;
/// Server-reflexive or relay candidates only.
@property (nonatomic, readonly, nullable) NSString *localPublicIp;
/// Server-reflexive or relay candidates only.
@property (nonatomic, readonly, nullable) NSString *remotePublicIp;
@property (nonatomic, readonly) SCTCallAddressKind localAddressKind;
@property (nonatomic, readonly) SCTCallAddressKind remoteAddressKind;

- (instancetype)initWithLocalType:(SCTCallCandidateType)localType
                       remoteType:(SCTCallCandidateType)remoteType
                         protocol:(nullable NSString *)protocol
                    relayProtocol:(nullable NSString *)relayProtocol
                      networkType:(SCTNetworkType)networkType
                              vpn:(BOOL)vpn
                    localPublicIp:(nullable NSString *)localPublicIp
                   remotePublicIp:(nullable NSString *)remotePublicIp
                 localAddressKind:(SCTCallAddressKind)localAddressKind
                remoteAddressKind:(SCTCallAddressKind)remoteAddressKind NS_DESIGNATED_INITIALIZER;

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

@end

NS_SWIFT_NAME(CallDiagnosticsBatch.IceGathering)
@interface SCTCallDiagnosticIceGathering : SCTCallDiagnosticPayload

@property (nonatomic, readonly) uint32_t hostCount;
@property (nonatomic, readonly) uint32_t srflxCount;
@property (nonatomic, readonly) uint32_t relayCount;
@property (nonatomic, readonly) uint32_t errorCount;
@property (nonatomic, readonly) uint32_t durationMs;
/// For `SCTCallEventNameIceCandidateError`: the STUN or TURN URL, without credentials.
@property (nonatomic, readonly, nullable) NSString *errorUrl;
@property (nonatomic, readonly) uint32_t errorCode;
@property (nonatomic, readonly, nullable) NSString *errorText;

- (instancetype)initWithHostCount:(uint32_t)hostCount
                       srflxCount:(uint32_t)srflxCount
                       relayCount:(uint32_t)relayCount
                       errorCount:(uint32_t)errorCount
                       durationMs:(uint32_t)durationMs
                         errorUrl:(nullable NSString *)errorUrl
                        errorCode:(uint32_t)errorCode
                        errorText:(nullable NSString *)errorText NS_DESIGNATED_INITIALIZER;

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

@end

NS_SWIFT_NAME(CallDiagnosticsBatch.TrackInfo)
@interface SCTCallDiagnosticTrackInfo : SCTCallDiagnosticPayload

@property (nonatomic, readonly) SCTCallMediaKind kind;
/// "added", "ended", "muted", "unmuted", "enabled", "disabled" or "replaced".
@property (nonatomic, readonly, nullable) NSString *action;
/// For remote tracks.
@property (nonatomic, readonly, nullable) NSString *remoteParticipant;
@property (nonatomic, readonly, nullable) NSString *readyState;
/// For local tracks: "camera", "mic" or "screen".
@property (nonatomic, readonly, nullable) NSString *source;

- (instancetype)initWithKind:(SCTCallMediaKind)kind
                      action:(nullable NSString *)action
           remoteParticipant:(nullable NSString *)remoteParticipant
                  readyState:(nullable NSString *)readyState
                      source:(nullable NSString *)source NS_DESIGNATED_INITIALIZER;

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

@end

NS_SWIFT_NAME(CallDiagnosticsBatch.ParticipantMedia)
@interface SCTCallDiagnosticParticipantMedia : SCTCallDiagnosticPayload

/// May be this client's own participant.
@property (nonatomic, readonly, nullable) NSString *participant;
@property (nonatomic, readonly) BOOL muted;
@property (nonatomic, readonly) BOOL videoOn;
@property (nonatomic, readonly) BOOL screenSharing;
@property (nonatomic, readonly, nullable) NSString *changedBy;
/// YES when forced by call permissions, not by a person.
@property (nonatomic, readonly) BOOL byPolicy;

- (instancetype)initWithParticipant:(nullable NSString *)participant
                              muted:(BOOL)muted
                            videoOn:(BOOL)videoOn
                      screenSharing:(BOOL)screenSharing
                          changedBy:(nullable NSString *)changedBy
                           byPolicy:(BOOL)byPolicy NS_DESIGNATED_INITIALIZER;

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

@end

NS_SWIFT_NAME(CallDiagnosticsBatch.NetworkChange)
@interface SCTCallDiagnosticNetworkChange : SCTCallDiagnosticPayload

@property (nonatomic, readonly) SCTNetworkType networkType;
/// e.g. "4g" or "5g", when known.
@property (nonatomic, readonly, nullable) NSString *cellularGeneration;

- (instancetype)initWithNetworkType:(SCTNetworkType)networkType
                 cellularGeneration:(nullable NSString *)cellularGeneration NS_DESIGNATED_INITIALIZER;

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

@end

NS_SWIFT_NAME(CallDiagnosticsBatch.AppStateChange)
@interface SCTCallDiagnosticAppStateChange : SCTCallDiagnosticPayload

/// "foreground", "background", "hidden", "visible" or "frozen".
@property (nonatomic, readonly, nonnull) NSString *state;

- (instancetype)initWithState:(nonnull NSString *)state NS_DESIGNATED_INITIALIZER;

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

@end

NS_SWIFT_NAME(CallDiagnosticsBatch.DeviceChange)
@interface SCTCallDiagnosticDeviceChange : SCTCallDiagnosticPayload

@property (nonatomic, readonly) SCTCallMediaKind kind;
/// The audio output route: "speaker", "earpiece", "bluetooth" or "wired".
@property (nonatomic, readonly, nullable) NSString *route;
/// "added", "removed" or "selected".
@property (nonatomic, readonly, nullable) NSString *action;
/// Which device changed, if known.
@property (nonatomic, readonly) SCTCallDeviceRole role;
/// The label of that device; nil if unavailable.
@property (nonatomic, readonly, nullable) NSString *label;

- (instancetype)initWithKind:(SCTCallMediaKind)kind
                       route:(nullable NSString *)route
                      action:(nullable NSString *)action
                        role:(SCTCallDeviceRole)role
                       label:(nullable NSString *)label NS_DESIGNATED_INITIALIZER;

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

@end

NS_SWIFT_NAME(CallDiagnosticsBatch.CodecInfo)
@interface SCTCallDiagnosticCodecInfo : SCTCallDiagnosticPayload

@property (nonatomic, readonly) SCTCallMediaKind kind;
@property (nonatomic, readonly) BOOL outbound;
@property (nonatomic, readonly, nullable) NSString *mimeType;
@property (nonatomic, readonly) uint32_t clockRate;
@property (nonatomic, readonly, nullable) NSString *remoteParticipant;

- (instancetype)initWithKind:(SCTCallMediaKind)kind
                    outbound:(BOOL)outbound
                    mimeType:(nullable NSString *)mimeType
                   clockRate:(uint32_t)clockRate
           remoteParticipant:(nullable NSString *)remoteParticipant NS_DESIGNATED_INITIALIZER;

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

@end

NS_SWIFT_NAME(CallDiagnosticsBatch.EndInfo)
@interface SCTCallDiagnosticEndInfo : SCTCallDiagnosticPayload

@property (nonatomic, readonly) SCTCallEndReason reason;
/// The participant that ended it, when known.
@property (nonatomic, readonly, nullable) NSString *by;

- (instancetype)initWithReason:(SCTCallEndReason)reason
                            by:(nullable NSString *)by NS_DESIGNATED_INITIALIZER;

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

@end

NS_SWIFT_NAME(CallDiagnosticsBatch.TelemetryDrop)
@interface SCTCallDiagnosticTelemetryDrop : SCTCallDiagnosticPayload

@property (nonatomic, readonly) uint32_t events;
@property (nonatomic, readonly) uint32_t sampleBlocks;
@property (nonatomic, readonly) uint32_t logLines;
/// "buffer-full", "store-full", "expired" or "rate-limit".
@property (nonatomic, readonly, nullable) NSString *reason;

- (instancetype)initWithEvents:(uint32_t)events
                  sampleBlocks:(uint32_t)sampleBlocks
                      logLines:(uint32_t)logLines
                        reason:(nullable NSString *)reason NS_DESIGNATED_INITIALIZER;

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

@end

/// call.trace(name, data). The name is namespaced ("app.*"); at most 1 KB of payload and at most
/// 2 events per second.
NS_SWIFT_NAME(CallDiagnosticsBatch.AppEvent)
@interface SCTCallDiagnosticAppEvent : SCTCallDiagnosticPayload

@property (nonatomic, readonly, nonnull) NSString *name;
@property (nonatomic, readonly, nonnull) NSDictionary<NSString *, NSString *> *data;

- (instancetype)initWithName:(nonnull NSString *)name
                        data:(nonnull NSDictionary<NSString *, NSString *> *)data NS_DESIGNATED_INITIALIZER;

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

@end

NS_ASSUME_NONNULL_END
