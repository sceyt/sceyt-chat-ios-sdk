//
//  SCTTypes.h
//  SceytChat
//
//  Copyright © 2021 Sceyt LLC. All rights reserved.
//

#ifndef SCTTypes_h
#define SCTTypes_h
#import <Foundation/Foundation.h>

@class SCTMessage;
@class SCTReaction;
@class SCTChannel;
@class SCTUser;
@class SCTRole;
@class SCTMember;
@class SCTError;
@class SCTAttachment;
@class SCTMarker;
@class SCTChannelInviteKeyRequest;
@class SCTChannelInviteKeyCreateParam;
@class SCTChannelInviteKeyUpdateParam;
@class SCTChannelInviteKeyRevokeParam;
@class SCTChannelInviteKeyDeleteParam;
@class SCTChannelInviteKeyGetInviteKeyParam;
@class SCTChannelInviteKeyGetInviteKeysParam;
@class SCTChannelInviteKeyGetRevokedParam;
@class SCTChannelInviteKeyRegenerateParam;
@class SCTChannelInviteKey;
@class SCTChannelInviteKeyResponse;
@class SCTMessageListMarker;
@class SCTAttachmentListQuery;
@class SCTMessageListQuery;
@class SCTReactionListQuery;
@class SCTChannelListQuery;
@class SCTMemberListQuery;
@class SCTUserListQuery;
@class SCTBlockedUserListQuery;
@class SCTBlockedMemberListQuery;
@class SCTBlockedChannelListQuery;
@class SCTHiddenChannelListQuery;
@class SCTMessageMarkerListQuery;
@class SCTMessageListQueryByType;
@class SCTContactDiscovery;
@class SCTContact;
@class SCTUserSettings;
@class SCTSignal;
@class SCTLinkDetails;
@class SCTPrivacyException;
@class SCTPrivacyExceptionListQuery;
@class SCTUnreadMentionsListQuery;
@class SCTMetaFilter;
@class SCTTurnServer;
@class SCTSignalCall;
@class SCTTelemetryBatch;
@class SCTCallDiagnosticsBatch;
@class SCTCallDetailRecord;
@class SCTCDRParticipant;
@class SCTCDRListQuery;
@class SCTPollOption;
@class SCTPollOptionBuilder;
@class SCTPollBuilder;
@class SCTPollVote;
@class SCTPollDetails;
@class SCTPollBuilder;
@class SCTPollVotesListQuery;
@class SCTChangedVotes;
@class SCTVoteDetails;
@class SCTPinDetails;
@class SCTPinnedMessage;
@class SCTPinnedMessagesListQuery;
@class SCTSessionData;
@class SCTSDPData;
@class SCTMedia;
@class SCTIceCandidate;
@class SCTFingerprint;
@class SCTCodec;
@class SCTSsrc;
@class SCTSsrcGroup;
@class SCTMappingEntry;
@class SCTFmtpParam;
@class SCTUserEvent;

NS_SWIFT_NAME(UserId)
typedef NSString * SCTUserId NS_SWIFT_BRIDGED_TYPEDEF;
NS_SWIFT_NAME(ContactId)
typedef NSString * SCTContactId NS_SWIFT_BRIDGED_TYPEDEF;
NS_SWIFT_NAME(ChannelId)
typedef UInt64 SCTChannelId NS_SWIFT_BRIDGED_TYPEDEF;
NS_SWIFT_NAME(MessageId)
typedef UInt64 SCTMessageId NS_SWIFT_BRIDGED_TYPEDEF;
NS_SWIFT_NAME(AttachmentId)
typedef UInt64 SCTAttachmentId NS_SWIFT_BRIDGED_TYPEDEF;
NS_SWIFT_NAME(ReactionId)
typedef UInt64 SCTReactionId NS_SWIFT_BRIDGED_TYPEDEF;


typedef NS_ENUM(NSUInteger, SCTConnectionState) {
    SCTConnectionStateConnecting,
    SCTConnectionStateReconnecting,
    SCTConnectionStateConnected,
    SCTConnectionStateDisconnected,
    SCTConnectionStateFailed
}NS_SWIFT_NAME(ConnectionState);

typedef NS_ENUM(NSInteger, SCTPresenceState) {
    SCTPresenceStateOffline,
    SCTPresenceStateOnline,
    SCTPresenceStateInvisible,
    SCTPresenceStateAway,
    SCTPresenceStateDND,
}NS_SWIFT_NAME(PresenceState);

typedef NS_ENUM(NSUInteger, SCTDeleteMessageType) {
    SCTDeleteMessageTypeDeleteHard,
    SCTDeleteMessageTypeDeleteForEveryone,
    SCTDeleteMessageTypeDeleteForMe
}NS_SWIFT_NAME(DeleteMessageType);

typedef NS_ENUM(NSInteger, SCTUserState) {
    SCTUserStateActive,
    SCTUserStateInactive,
    SCTUserStateDeleted,
}NS_SWIFT_NAME(UserState);

//The search operator types.
typedef NS_ENUM(NSInteger, SCTSearchQueryOperator) {
    SCTSearchQueryOperatorNone,
    SCTSearchQueryOperatorContains,
    SCTSearchQueryOperatorBegins,
    SCTSearchQueryOperatorEQ,
    SCTSearchQueryOperatorLT,
    SCTSearchQueryOperatorLTE,
    SCTSearchQueryOperatorGT,
    SCTSearchQueryOperatorGTE,
    SCTSearchQueryOperatorIn,
    SCTSearchQueryOperatorBetween,
}NS_SWIFT_NAME(SearchQueryOperator);

typedef NS_ENUM(NSInteger, SCTMessageQueryDirection) {
    SCTMessageQueryDirectionNext,
    SCTMessageQueryDirectionPrevious,
    SCTMessageQueryDirectionNear,
}NS_SWIFT_NAME(MessageQueryDirection);

typedef NS_ENUM(NSInteger, SCTMessageQuerySearchKey) {
    SCTMessageQuerySearchKeyBody,
    SCTMessageQuerySearchKeyType,
    SCTMessageQuerySearchKeyAttachmentType,
}NS_SWIFT_NAME(MessageQuerySearchKey);

typedef NS_ENUM(NSInteger, SCTQueryOrderType) {
    SCTQueryOrderChronological,
    SCTQueryOrderAscending,
    SCTQueryOrderDescending
}NS_SWIFT_NAME(QueryOrderType);

//The order type for `SCTChannelListQuery`.
typedef NS_ENUM(NSInteger, SCTChannelListOrder) {
    //Last message order for group channel.
    SCTChannelListOrderLastMessage,
    //creation date order for group channel.
    SCTChannelListOrderCreatedAt,
}NS_SWIFT_NAME(ChannelListOrder);

//The filter type for `SCTChannelListQuery`.
typedef NS_ENUM(NSInteger, SCTChannelListFilterKey) {
    SCTChannelListFilterNone,
    SCTChannelListFilterSubject,
    SCTChannelListFilterURI,
    SCTChannelListFilterLabel,
    SCTChannelListFilterUser
}NS_SWIFT_NAME(ChannelListFilterKey);

//The order type for `SCTUserListOrder`.
typedef NS_ENUM(NSInteger, SCTUserListOrder) {
    SCTUserListOrderFirstName,
    SCTUserListOrderLastName,
}NS_SWIFT_NAME(UserListOrder);

//The order type for `SCTMemberListOrder`.
typedef NS_ENUM(NSInteger, SCTMemberListOrder) {
    SCTMemberListOrderUsername,
    SCTMemberListOrderFirstName,
    SCTMemberListOrderLastName,
}NS_SWIFT_NAME(MemberListOrder);

//The filter type for `SCTUserListFilterType`.
typedef NS_ENUM(NSInteger, SCTUserListFilterType) {
    SCTUserListFilterTypeAll,
    SCTUserListFilterTypeUsername,
    SCTUserListFilterTypeFirstName,
    SCTUserListFilterTypeLastName,
}NS_SWIFT_NAME(UserListFilterType);

//The query type for `SCTMemberListQueryType`.
typedef NS_ENUM(NSInteger, SCTMemberListQueryType) {
    SCTMemberListQueryAll,
    SCTMemberListQueryPrivileged,
}NS_SWIFT_NAME(MemberListQueryType);

typedef NS_ENUM(NSInteger, SCTMessageDeliveryStatus) {
    SCTMessageDeliveryStatusPending,
    SCTMessageDeliveryStatusSent,
    SCTMessageDeliveryStatusReceived,
    SCTMessageDeliveryStatusDisplayed,
    SCTMessageDeliveryStatusFailed
}NS_SWIFT_NAME(MessageDeliveryStatus);

typedef NS_ENUM(NSInteger, SCTMessageState) {
    SCTMessageStateUnmodified,
    SCTMessageStateEdited,
    SCTMessageStateDeleted,
    SCTMessageStateModerated,
}NS_SWIFT_NAME(MessageState);

typedef NS_ENUM(NSInteger, SCTLogLevel) {
    SCTLogLevelNone,
    SCTLogLevelFatal,
    SCTLogLevelError,
    SCTLogLevelWarning,
    SCTLogLevelInfo,
    SCTLogLevelVerbose
}NS_SWIFT_NAME(LogLevel);

typedef NS_ENUM(NSInteger, SCTPrivacyAccess) {
    SCTPrivacyAccessDefault,
    SCTPrivacyAccessAnybody,
    SCTPrivacyAccessNobody,
    SCTPrivacyAccessContacts,
}NS_SWIFT_NAME(PrivacyAccess);

typedef NS_ENUM(NSInteger, SCTPrivacyKey) {
    SCTPrivacyKeyLastActiveAt,
    SCTPrivacyKeyPresenceState,
    SCTPrivacyKeyPresenceStatus,
    SCTPrivacyKeyProfilePhoto,
    SCTPrivacyKeyAddToChannels,
    SCTPrivacyKeyForwardMessages,
    SCTPrivacyKeyReadReceipts,
    SCTPrivacyKeyCall,
    SCTPrivacyKeyCallWithRing,
}NS_SWIFT_NAME(PrivacyKey);

typedef NS_ENUM(NSInteger, SCTPrivacyType) {
    SCTPrivacyTypeInclusion,
    SCTPrivacyTypeExclusion,
}NS_SWIFT_NAME(PrivacyType);

typedef NS_ENUM(NSInteger, SCTMediaFlow) {
    p2p,
    sfu,
    s2w,
}NS_SWIFT_NAME(MediaFlow);

typedef NS_ENUM(NSInteger, CDRCallState) {
    CDRCallStateOngoing,
    CDRCallStateClosed,
}NS_SWIFT_NAME(CallState);

typedef NS_ENUM(NSUInteger, SCTSignalEvent) {
    SCTSignalEventJoin,
    SCTSignalEventLeave,
    SCTSignalEventOffer,
    SCTSignalEventAnswer,
    SCTSignalEventConnect,
    SCTSignalEventError,
    SCTSignalEventKick,
    SCTSignalEventSuccess,
    SCTSignalEventInvite,
    SCTSignalEventDecline,
    SCTSignalEventRinging,
    SCTSignalEventInfo,
    SCTSignalEventUpdate,
    SCTSignalEventClose,
    SCTSignalEventIce,
    SCTSignalEventGetCall,
    SCTSignalEventSwitchMediaFlow,
    SCTSignalEventNoAnswer,
    SCTSignalEventMediaConnected,
    SCTSignalEventMute,
    SCTSignalEventUnMute,
    SCTSignalEventHold,
    SCTSignalEventUnHold,
    SCTSignalEventVideoOn,
    SCTSignalEventVideoOff,
    SCTSignalEventScreenShareOn,
    SCTSignalEventScreenShareOff,
    SCTSignalEventCreate,
    SCTSignalEventSessionRenewed,
    SCTSignalEventDisableRemoteAudio,
    SCTSignalEventDisableRemoteVideo,
    SCTSignalEventCallPermissionsUpdate,
    SCTSignalEventParticipantPermissionsUpdate,
}NS_SWIFT_NAME(Signal.Event);

typedef NS_ENUM(NSInteger, SCTSignalOptionsCase) {
    SCTSignalOptionsCaseNotSet      = 0,
    SCTSignalOptionsCaseSettings    = 16,
    SCTSignalOptionsCaseJoinOptions = 17,
}NS_SWIFT_NAME(Signal.OptionsCase);

typedef NS_ENUM(NSUInteger, SCTParticipantState) {
    SCTParticipantStateIdle,
    SCTParticipantStateRinging,
    SCTParticipantStateJoined,
    SCTParticipantStateLeft,
    SCTParticipantStateDeclined,
    SCTParticipantStateKicked,
    SCTParticipantStateNoAnswer,
}NS_SWIFT_NAME(ParticipantState);

typedef NS_ENUM(NSUInteger, SCTParticipantConnectionState) {
    SCTParticipantConnectionStateIdle,
    SCTParticipantConnectionStateConnecting,
    SCTParticipantConnectionStateConnected,
    SCTParticipantConnectionStateReconnecting,
    SCTParticipantConnectionStateDisconnected,
}NS_SWIFT_NAME(ParticipantMediaConnectionState);

//MARK: - SDP Enums
typedef NS_ENUM(NSInteger, SCTMediaType) {
    SCTMediaTypeAudio = 0,
    SCTMediaTypeVideo = 1,
    SCTMediaTypeUnspecified = 2,
}NS_SWIFT_NAME(MediaType);

typedef NS_ENUM(NSInteger, SCTMediaDirection) {
    SCTMediaDirectionSendRecv = 0,
    SCTMediaDirectionSendOnly = 1,
    SCTMediaDirectionRecvOnly = 2,
    SCTMediaDirectionInactive = 3,
    SCTMediaDirectionUnspecified = 4,
}NS_SWIFT_NAME(MediaDirection);

typedef NS_ENUM(NSInteger, SCTHashFunction) {
    SCTHashFunctionSHA256 = 0,
    SCTHashFunctionSHA1 = 1,
    SCTHashFunctionSHA384 = 2,
    SCTHashFunctionSHA512 = 3,
    SCTHashFunctionMD5 = 4,
}NS_SWIFT_NAME(HashFunction);

typedef NS_ENUM(NSInteger, SCTDTLSSetup) {
    SCTDTLSSetupActive = 0,
    SCTDTLSSetupPassive = 1,
    SCTDTLSSetupActPass = 2,
}NS_SWIFT_NAME(DTLSSetup);

typedef NS_ENUM(NSInteger, SCTIceCandidateProtocol) {
    SCTIceCandidateProtocolUDP = 0,
    SCTIceCandidateProtocolTCP = 1,
}NS_SWIFT_NAME(IceCandidateProtocol);

typedef NS_ENUM(NSInteger, SCTIceCandidateType) {
    SCTIceCandidateTypeHost = 0,
    SCTIceCandidateTypeSRFLX = 1,
    SCTIceCandidateTypePRFLX = 2,
    SCTIceCandidateTypeRelay = 3,
}NS_SWIFT_NAME(IceCandidateType);

typedef NS_ENUM(NSInteger, SCTIceCandidateTcpType) {
    SCTIceCandidateTcpTypeActive = 0,
    SCTIceCandidateTcpTypePassive = 1,
    SCTIceCandidateTcpTypeSO = 2,
}NS_SWIFT_NAME(IceCandidateTcpType);

//MARK: - Call Telemetry Enums
typedef NS_ENUM(NSInteger, SCTClientPlatform) {
    SCTClientPlatformUnspecified = 0,
    SCTClientPlatformWeb = 1,
    SCTClientPlatformIos = 2,
    SCTClientPlatformAndroid = 3,
}NS_SWIFT_NAME(TelemetryBatch.ClientPlatform);

typedef NS_ENUM(NSInteger, SCTNetworkType) {
    SCTNetworkTypeUnspecified = 0,
    SCTNetworkTypeWifi = 1,
    SCTNetworkTypeCellular = 2,
    SCTNetworkTypeEthernet = 3,
    SCTNetworkTypeVpn = 4,
    SCTNetworkTypeOther = 5,
    SCTNetworkTypeNone = 6,
}NS_SWIFT_NAME(TelemetryBatch.NetworkType);

typedef NS_ENUM(NSInteger, SCTStreamKind) {
    SCTStreamKindUnspecified = 0,
    SCTStreamKindAudioOutbound = 1,
    SCTStreamKindAudioInbound = 2,
    SCTStreamKindVideoOutbound = 3,
    SCTStreamKindVideoInbound = 4,
    /// The selected candidate pair.
    SCTStreamKindPath = 5,
}NS_SWIFT_NAME(TelemetryBatch.StreamKind);

/// WebRTC stats and the SDK-configured video frame rate, as integers. Units: µs for times and
/// delays, ms for durations, ×1000 for fps, ×1e6 for audio energy and fractions.
typedef NS_ENUM(NSInteger, SCTStatField) {
    SCTStatFieldUnspecified = 0,

    // outbound-rtp (audio and video)
    SCTStatFieldPacketsSent = 1,
    SCTStatFieldBytesSent = 2,
    SCTStatFieldRetransmittedPacketsSent = 3,
    SCTStatFieldRetransmittedBytesSent = 4,
    SCTStatFieldNackReceived = 5,
    SCTStatFieldPliReceived = 6,
    SCTStatFieldFirReceived = 7,
    SCTStatFieldTargetBitrate = 8,
    // outbound-rtp video
    SCTStatFieldFramesEncoded = 10,
    SCTStatFieldFramesSent = 11,
    SCTStatFieldTotalEncodeTime = 12,
    SCTStatFieldQualityLimitationReason = 13,
    SCTStatFieldQualityLimitationResolutionChanges = 14,

    // remote-inbound-rtp
    SCTStatFieldRemoteRoundTripTime = 20,
    SCTStatFieldRemoteFractionLost = 21,
    SCTStatFieldRemotePacketsLost = 22,
    SCTStatFieldRemoteJitter = 23,

    // inbound-rtp (audio and video)
    SCTStatFieldPacketsReceived = 30,
    SCTStatFieldPacketsLost = 31,
    SCTStatFieldJitter = 32,
    SCTStatFieldBytesReceived = 33,
    SCTStatFieldJitterBufferDelay = 34,
    SCTStatFieldJitterBufferEmittedCount = 35,
    SCTStatFieldNackSent = 36,
    SCTStatFieldPliSent = 37,
    // inbound-rtp audio
    SCTStatFieldTotalSamplesReceived = 40,
    SCTStatFieldConcealedSamples = 41,
    SCTStatFieldConcealmentEvents = 42,
    SCTStatFieldTotalAudioEnergy = 43,
    // inbound-rtp video
    SCTStatFieldFramesReceived = 50,
    SCTStatFieldFramesDecoded = 51,
    SCTStatFieldFramesDropped = 52,
    SCTStatFieldFreezeCount = 53,
    SCTStatFieldTotalFreezesDuration = 54,

    // both directions, video
    SCTStatFieldFrameWidth = 60,
    SCTStatFieldFrameHeight = 61,
    SCTStatFieldFramesPerSecond = 62,
    /// The stream's configured target frame rate, ×1000. Video MOS assumes 20 fps when it is missing.
    SCTStatFieldTargetFramesPerSecond = 63,

    // candidate-pair (SCTStreamKindPath)
    SCTStatFieldCurrentRoundTripTime = 70,
    SCTStatFieldAvailableOutgoingBitrate = 71,
    SCTStatFieldPathBytesSent = 72,
    SCTStatFieldPathBytesReceived = 73,
}NS_SWIFT_NAME(TelemetryBatch.StatField);

typedef NS_ENUM(NSInteger, SCTTelemetryRejectReason) {
    SCTTelemetryRejectReasonUnspecified = 0,
    SCTTelemetryRejectReasonMalformed = 1,
    SCTTelemetryRejectReasonTooLarge = 2,
    /// Older than the server's resend window.
    SCTTelemetryRejectReasonTooOld = 3,
    /// Telemetry is off for this app.
    SCTTelemetryRejectReasonDisabled = 4,
}NS_SWIFT_NAME(TelemetryBatch.RejectReason);

//MARK: - Call Diagnostics Enums
typedef NS_ENUM(NSInteger, SCTTelemetryLevel) {
    SCTTelemetryLevelUnspecified = 0,
    SCTTelemetryLevelDebug = 1,
    SCTTelemetryLevelInfo = 2,
    SCTTelemetryLevelWarning = 3,
    SCTTelemetryLevelError = 4,
}NS_SWIFT_NAME(CallDiagnosticsBatch.Level);

/// The v1 event catalog. Numbers are grouped by category; the catalog fixes each name's
/// category and payload, and whether it carries an outcome.
typedef NS_ENUM(NSInteger, SCTCallEventName) {
    SCTCallEventNameUnspecified = 0,

    // Lifecycle (with an outcome)
    /// The shared WebSocket connecting or reconnecting.
    SCTCallEventNameChatConnect = 1,
    SCTCallEventNameCallCreate = 2,
    /// Join request to join response (gets the call session id).
    SCTCallEventNameCallJoin = 3,
    /// Offer to answer applied.
    SCTCallEventNameNegotiation = 4,
    /// ICE checking to connected.
    SCTCallEventNameIceConnect = 5,
    /// Connected to the first audio or video decoded.
    SCTCallEventNameFirstMedia = 6,
    SCTCallEventNameReconnect = 7,
    /// Mute or unmute.
    SCTCallEventNameMicChange = 8,
    /// Camera on or off.
    SCTCallEventNameCameraChange = 9,
    SCTCallEventNameScreenShareChange = 10,
    /// P2P to SFU or back.
    SCTCallEventNameMediaFlowSwitch = 11,
    /// The microphone or camera permission.
    SCTCallEventNameMediaPermission = 12,
    /// The last event of the join attempt; its payload is `SCTCallDiagnosticEndInfo`.
    SCTCallEventNameJoinAttemptEnded = 13,

    // Signals
    /// Outcome: acknowledged, error, timeout, or blocked on the device.
    SCTCallEventNameSignalSent = 20,
    /// Outcome: applied, or a failure with the reason it was ignored.
    SCTCallEventNameSignalReceived = 21,

    // Connection
    SCTCallEventNameConnectionCreated = 30,
    SCTCallEventNameConnectionClosed = 31,
    SCTCallEventNamePeerConnectionState = 32,
    SCTCallEventNameIceConnectionState = 33,
    SCTCallEventNameIceGatheringDone = 34,
    SCTCallEventNameIceCandidateError = 35,
    SCTCallEventNameSelectedPathChanged = 36,
    SCTCallEventNameDtlsState = 37,
    /// Setting the local or remote description, with an outcome.
    SCTCallEventNameSdpApplied = 38,

    // Media and participants, as this client sees them
    SCTCallEventNameLocalTrack = 40,
    SCTCallEventNameRemoteTrack = 41,
    SCTCallEventNameCodecChanged = 42,
    /// Muted, video on and so on for a participant, and who changed it.
    SCTCallEventNameParticipantMedia = 43,
    SCTCallEventNameParticipantState = 44,
    SCTCallEventNameCallState = 45,

    // Environment
    SCTCallEventNameNetworkChanged = 50,
    SCTCallEventNameAppStateChanged = 51,
    SCTCallEventNameDeviceChanged = 52,

    // Telemetry about itself
    SCTCallEventNameTelemetryDropped = 60,

    /// An app event (call.trace).
    SCTCallEventNameAppEvent = 70,

    /// An unexpected SDK error not covered above.
    SCTCallEventNameSdkError = 80,
}NS_SWIFT_NAME(CallDiagnosticsBatch.EventName);

typedef NS_ENUM(NSInteger, SCTCallOutcomeStatus) {
    SCTCallOutcomeStatusUnspecified = 0,
    SCTCallOutcomeStatusAttempt = 1,
    SCTCallOutcomeStatusSuccess = 2,
    SCTCallOutcomeStatusFailure = 3,
    SCTCallOutcomeStatusCancelled = 4,
}NS_SWIFT_NAME(CallDiagnosticsBatch.OutcomeStatus);

typedef NS_ENUM(NSInteger, SCTCallCandidateType) {
    SCTCallCandidateTypeUnspecified = 0,
    SCTCallCandidateTypeHost = 1,
    SCTCallCandidateTypeSrflx = 2,
    SCTCallCandidateTypePrflx = 3,
    SCTCallCandidateTypeRelay = 4,
}NS_SWIFT_NAME(CallDiagnosticsBatch.CandidateType);

typedef NS_ENUM(NSInteger, SCTCallAddressKind) {
    SCTCallAddressKindUnspecified = 0,
    SCTCallAddressKindPublic = 1,
    SCTCallAddressKindPrivate = 2,
    SCTCallAddressKindLinkLocal = 3,
    SCTCallAddressKindMdns = 4,
    SCTCallAddressKindLoopback = 5,
}NS_SWIFT_NAME(CallDiagnosticsBatch.AddressKind);

typedef NS_ENUM(NSInteger, SCTCallMediaKind) {
    SCTCallMediaKindUnspecified = 0,
    SCTCallMediaKindAudio = 1,
    SCTCallMediaKindVideo = 2,
}NS_SWIFT_NAME(CallDiagnosticsBatch.MediaKind);

typedef NS_ENUM(NSInteger, SCTCallDeviceRole) {
    SCTCallDeviceRoleUnspecified = 0,
    SCTCallDeviceRoleMicrophone = 1,
    SCTCallDeviceRoleSpeaker = 2,
    SCTCallDeviceRoleCamera = 3,
}NS_SWIFT_NAME(CallDiagnosticsBatch.DeviceRole);

/// Why a join attempt ended.
typedef NS_ENUM(NSInteger, SCTCallEndReason) {
    SCTCallEndReasonUnspecified = 0,
    // Seen by the client
    SCTCallEndReasonLocalHangup = 1,
    SCTCallEndReasonRemoteHangup = 2,
    SCTCallEndReasonClosedByHost = 3,
    SCTCallEndReasonNetworkLost = 4,
    SCTCallEndReasonIceFailed = 5,
    SCTCallEndReasonMediaPermissionDenied = 6,
    SCTCallEndReasonRejected = 7,
    SCTCallEndReasonNoAnswer = 8,
    /// Any other error; the details go in the event's outcome error.
    SCTCallEndReasonFailed = 9,
    // Seen only by the server
    SCTCallEndReasonTimedOut = 20,
    SCTCallEndReasonRemoved = 21,
    SCTCallEndReasonCallClosed = 22,
    /// The client vanished, e.g. the app was killed.
    SCTCallEndReasonClientGone = 23,
}NS_SWIFT_NAME(CallDiagnosticsBatch.EndReason);

typedef NS_ENUM(NSInteger, SCTPinType) {
    SCTPinTypeShared = 0,
    SCTPinTypePersonal = 1,
}NS_SWIFT_NAME(PinType);

typedef NS_ENUM(NSInteger, SCTPinTypeFilter) {
    SCTPinTypeFilterShared = 0,
    SCTPinTypeFilterPersonal = 1,
    SCTPinTypeFilterAll = 2,
}NS_SWIFT_NAME(PinTypeFilter);

typedef NS_ENUM(NSInteger, SCTPinnedMessagesOrder) {
    SCTPinnedMessagesOrderAsc = 0,
    SCTPinnedMessagesOrderDesc = 1,
}NS_SWIFT_NAME(PinnedMessagesOrder);

typedef void(^SCTCompletion)(SCTError * _Nullable)
NS_SWIFT_NAME(Completion);
typedef void(^SCTUserProfileCompletion)(SCTUser * _Nullable, SCTError * _Nullable)
NS_SWIFT_NAME(UserProfileCompletion);
typedef void(^SCTChannelCompletion)(SCTChannel * _Nullable, SCTError * _Nullable)
NS_SWIFT_NAME(ChannelCompletion);
typedef void(^SCTGetUsersCompletion)(NSArray <SCTUser *> * _Nullable, SCTError *_Nullable)
NS_SWIFT_NAME(GetUsersCompletion);
typedef void(^SCTGetRolesCompletion)(NSArray <SCTRole *> * _Nullable, SCTError * _Nullable)
NS_SWIFT_NAME(GetRolesCompletion);
typedef void(^SCTGetUnreadCountCompletion)(NSUInteger totalUnreadChannelCount, NSUInteger totalUnreadMessageCount, SCTError * _Nullable)
NS_SWIFT_NAME(GetUnreadCountCompletion);
typedef void(^SCTMessageCompletion)(SCTMessage * _Nullable, SCTError * _Nullable)
NS_SWIFT_NAME(MessageCompletion);
typedef void(^SCTReactionCompletion)(SCTReaction * _Nullable, SCTMessage * _Nullable, SCTError * _Nullable)
NS_SWIFT_NAME(ReactionCompletion);
typedef void(^SCTPollVoteCompletion)(SCTChangedVotes * _Nullable, SCTMessage * _Nullable, SCTError * _Nullable)
NS_SWIFT_NAME(PollVoteCompletion);
typedef void(^SCTClosePollCompletion)(SCTVoteDetails * _Nullable, SCTMessage * _Nullable, SCTError * _Nullable)
NS_SWIFT_NAME(ClosePollCompletion);
typedef void(^SCTReactionListQueryCompletion)(SCTReactionListQuery * _Nonnull, NSArray <SCTReaction *> * _Nullable newLoadedReactions, SCTError *_Nullable)
NS_SWIFT_NAME(ReactionListQueryCompletion);
typedef void(^SCTMessageMarkerListCompletion)(SCTMessageListMarker * _Nullable, SCTError *_Nullable)
NS_SWIFT_NAME(MessageMarkerListCompletion);
typedef void(^SCTChannelMembersCompletion)(SCTChannel * _Nullable, NSArray<SCTMember*> * _Nullable, SCTError * _Nullable)
NS_SWIFT_NAME(ChannelMembersCompletion);
typedef void(^SCTProgressCompletion)(double progress)
NS_SWIFT_NAME(ProgressCompletion);
typedef void(^SCTAttachmentCompletion)(SCTAttachment * _Nullable, SCTError * _Nullable)
NS_SWIFT_NAME(AttachmentCompletion);
typedef void(^SCTFileCompletion)(NSURL * _Nullable, SCTError * _Nullable)
NS_SWIFT_NAME(FileCompletion);
typedef void(^SCTMessageListQueryCompletion)(SCTMessageListQuery * _Nonnull, NSArray<SCTMessage *> * _Nullable, SCTError * _Nullable)
NS_SWIFT_NAME(MessageListQueryCompletion);
typedef void(^SCTMessageListCompletion)(NSArray<SCTMessage *> * _Nullable, SCTError * _Nullable)
NS_SWIFT_NAME(MessageListCompletion);
typedef void(^SCTMessageListQueryByTypeCompletion)(SCTMessageListQueryByType * _Nonnull, NSArray<SCTMessage *> * _Nullable, SCTError * _Nullable)
NS_SWIFT_NAME(MessageListQueryByTypeCompletion);
typedef void(^SCTAttachmentListQueryCompletion)(SCTAttachmentListQuery * _Nonnull, NSArray<SCTAttachment *> * _Nullable, NSArray <SCTUser *> * _Nullable ownerUsers, SCTError * _Nullable)
NS_SWIFT_NAME(AttachmentListQueryCompletion);
typedef void(^SCTMessageMarkerListQueryCompletion)(SCTMessageMarkerListQuery * _Nonnull, NSArray<SCTMarker *> * _Nullable newLoadedMarkers, SCTError *_Nullable)
NS_SWIFT_NAME(MessageMarkerListQueryCompletion);
typedef void(^SCTChannelListQueryCompletion)(SCTChannelListQuery * _Nonnull, NSArray <SCTChannel *> * _Nullable newLoadedChannels, SCTError *_Nullable)
NS_SWIFT_NAME(ChannelListQueryCompletion);
typedef void(^SCTBlockedChannelListQueryCompletion)(SCTBlockedChannelListQuery * _Nonnull, NSArray <SCTChannel *> * _Nullable newLoadedChannels, SCTError *_Nullable)
NS_SWIFT_NAME(BlockedChannelListQueryCompletion);
typedef void(^SCTHiddenChannelListQueryCompletion)(SCTHiddenChannelListQuery * _Nonnull, NSArray <SCTChannel *> * _Nullable newLoadedChannels, SCTError *_Nullable)
NS_SWIFT_NAME(HiddenChannelListQueryCompletion);
typedef void(^SCTMemberListQueryCompletion)(SCTMemberListQuery * _Nonnull, NSArray <SCTMember *> * _Nullable newLoadedMembers, SCTError *_Nullable)
NS_SWIFT_NAME(MemberListQueryCompletion);
typedef void(^SCTUserListQueryCompletion)(SCTUserListQuery * _Nonnull, NSArray <SCTUser *> * _Nullable newLoadedMembers, SCTError *_Nullable)
NS_SWIFT_NAME(UserListQueryCompletion);
typedef void(^SCTBlockedUserListQueryCompletion)(SCTBlockedUserListQuery * _Nonnull, NSArray <SCTUser *> * _Nullable newLoadedMembers, SCTError *_Nullable)
NS_SWIFT_NAME(BlockedUserListQueryCompletion);
typedef void(^SCTBlockedMemberListQueryCompletion)(SCTBlockedMemberListQuery * _Nonnull, NSArray <SCTMember *> * _Nullable newLoadedMembers, SCTError *_Nullable)
NS_SWIFT_NAME(BlockedMemberListQueryCompletion);
typedef void(^SCTPrivacyExceptionListCompletion)(SCTPrivacyExceptionListQuery * _Nonnull, NSArray<SCTPrivacyException *> * _Nullable, SCTError * _Nullable)
NS_SWIFT_NAME(PrivacyExceptionListCompletion);
typedef void(^SCTPrivacyExceptionUserListCompletion)(SCTPrivacyExceptionListQuery * _Nonnull, NSArray<SCTUserId> * _Nullable, SCTError * _Nullable)
NS_SWIFT_NAME(PrivacyExceptionUserListCompletion);
typedef void(^SCTPrivacyExceptionUpdateUserListCompletion)(SCTPrivacyExceptionListQuery * _Nonnull, NSArray<SCTUserId> * _Nullable added, NSArray<SCTUserId> * _Nullable removed, SCTError * _Nullable)
NS_SWIFT_NAME(PrivacyExceptionUpdateUserListCompletion);

typedef void(^SCTContactsDiscoveryCompletion)(NSArray <SCTContactDiscovery *> * _Nullable discoveries, NSArray <SCTContact *> * _Nullable contacts, SCTError *_Nullable)
NS_SWIFT_NAME(ContactsDiscoveryCompletion);
typedef void(^SCTContactsCompletion)(NSArray <SCTContact *> * _Nullable contacts, SCTError *_Nullable)
NS_SWIFT_NAME(ContactsCompletion);
typedef void(^SCTUserSettingsCompletion)(SCTUserSettings * _Nullable settings, SCTError *_Nullable)
NS_SWIFT_NAME(UserSettingsCallback);
typedef void(^SCTSignalCompletion)(SCTSignal * _Nullable, SCTError * _Nullable)
NS_SWIFT_NAME(SignalCompletion);
typedef void(^SCTLinkDetailsCompletion)(SCTLinkDetails * _Nullable, SCTError * _Nullable)
NS_SWIFT_NAME(LinkDetailsCompletion);
/// The outcome of a call telemetry batch, one of:
/// - `accepted` is YES: the server took the batch; it can be deleted on the device.
/// - `accepted` is NO and `error` is nil: the server rejected the batch for `rejectReason`; never resend it.
/// - `error` is set: the batch was not acknowledged (not connected, already pending, too large,
///   a timeout or a disconnect).
typedef void(^SCTTelemetryAckCompletion)(BOOL accepted, SCTTelemetryRejectReason rejectReason, SCTError * _Nullable error)
NS_SWIFT_NAME(TelemetryAckCompletion);

@class SCTUnreadMentionsListQuery;
typedef void(^SCTUnreadMentionsListQueryCompletion)(SCTUnreadMentionsListQuery * _Nonnull, NSArray<NSNumber *> * _Nullable messageIds, SCTError * _Nullable)
NS_SWIFT_NAME(UnreadMentionsListQueryCompletion);

typedef void(^SCTCDRListQueryCompletion)(SCTCDRListQuery * _Nonnull, NSArray<SCTCallDetailRecord *> * _Nullable, SCTError * _Nullable)
NS_SWIFT_NAME(CDRListQueryCompletion);

//MARK: - Poll Completion Handlers
typedef void(^SCTPollVotesListQueryCompletion)(SCTPollVotesListQuery * _Nonnull, NSArray<SCTPollVote *> * _Nullable, SCTError * _Nullable)
NS_SWIFT_NAME(PollVotesListQueryCompletion);

//MARK: - Pinned Message Completion Handlers
typedef void(^SCTPinnedMessagesListQueryCompletion)(SCTPinnedMessagesListQuery * _Nonnull, NSArray<SCTPinnedMessage *> * _Nullable, SCTError * _Nullable)
NS_SWIFT_NAME(PinnedMessagesListQueryCompletion);
typedef void(^SCTPinnedMessagesCompletion)(NSArray<SCTPinnedMessage *> * _Nullable, SCTError * _Nullable)
NS_SWIFT_NAME(PinnedMessagesCompletion);

//MARK: - Channel Invite Key Completion Handlers
typedef void(^SCTChannelInviteKeyCompletion)(SCTChannelInviteKey * _Nullable inviteKey, SCTError * _Nullable)
NS_SWIFT_NAME(ChannelInviteKeyCompletion);
typedef void(^SCTChannelInviteKeysCompletion)(NSArray<SCTChannelInviteKey *> * _Nullable inviteKeys, SCTError * _Nullable)
NS_SWIFT_NAME(ChannelInviteKeysCompletion);

//MARK: - Channel Invite Key Types

typedef NS_ENUM(NSInteger, SCTChannelInviteKeyRequestEvent) {
    SCTChannelInviteKeyRequestEventCreateChannelInviteKey = 0,
    SCTChannelInviteKeyRequestEventUpdateChannelInviteKey = 1,
    SCTChannelInviteKeyRequestEventGetChannelInviteKey = 2,
    SCTChannelInviteKeyRequestEventGetChannelInviteKeys = 3,
    SCTChannelInviteKeyRequestEventRegenerateChannelInviteKey = 4,
    SCTChannelInviteKeyRequestEventRevokeChannelInviteKey = 5,
    SCTChannelInviteKeyRequestEventDeleteRevokedChannelInviteKey = 6,
    SCTChannelInviteKeyRequestEventGetRevokedChannelInviteKeys = 7
}NS_SWIFT_NAME(ChannelInviteKeyRequestEvent);

@interface SCTChannelInviteKeyRequest : NSObject

@property (nonatomic, assign) SCTChannelInviteKeyRequestEvent event;
@property (nonatomic, nonnull) NSString *requestId;

// Parameters for different operations
@property (nonatomic, nonnull) SCTChannelInviteKeyCreateParam *createParam;
@property (nonatomic, nonnull) SCTChannelInviteKeyUpdateParam *updateParam;
@property (nonatomic, nonnull) SCTChannelInviteKeyRevokeParam *revokeParam;
@property (nonatomic, nonnull) SCTChannelInviteKeyDeleteParam *deleteParam;
@property (nonatomic, nonnull) SCTChannelInviteKeyGetInviteKeyParam *getInviteKeyParam;
@property (nonatomic, nonnull) SCTChannelInviteKeyGetInviteKeysParam *getInviteKeysParam;
@property (nonatomic, nonnull) SCTChannelInviteKeyGetRevokedParam *getRevokedParam;
@property (nonatomic, nonnull) SCTChannelInviteKeyRegenerateParam *regenerateParam;

@end

@interface SCTChannelInviteKeyCreateParam : NSObject
@property (nonatomic, nonnull) NSString *channelId;
@property (nonatomic, assign) uint32_t maxUses;
@property (nonatomic, assign) uint64_t expiresAt;
@property (nonatomic, assign) BOOL accessPriorHistory;
@end

@interface SCTChannelInviteKeyUpdateParam : NSObject
@property (nonatomic, nonnull) NSString *channelId;
@property (nonatomic, nonnull) NSString *key;
@property (nonatomic, assign) uint32_t maxUses;
@property (nonatomic, assign) uint64_t expiresAt;
@property (nonatomic, assign) BOOL accessPriorHistory;
@end

@interface SCTChannelInviteKeyRevokeParam : NSObject
@property (nonatomic, nonnull) NSString *channelId;
@property (nonatomic, nonnull) NSArray<NSString *> *keys;
@end

@interface SCTChannelInviteKeyDeleteParam : NSObject
@property (nonatomic, nonnull) NSString *channelId;
@property (nonatomic, nonnull) NSArray<NSString *> *keys;
@end

@interface SCTChannelInviteKeyGetInviteKeyParam : NSObject
@property (nonatomic, nonnull) NSString *channelId;
@property (nonatomic, nonnull) NSString *key;
@end

@interface SCTChannelInviteKeyGetInviteKeysParam : NSObject
@property (nonatomic, nonnull) NSString *channelId;
@end

@interface SCTChannelInviteKeyGetRevokedParam : NSObject
@property (nonatomic, nonnull) NSString *channelId;
@end

@interface SCTChannelInviteKeyRegenerateParam : NSObject
@property (nonatomic, nonnull) NSString *channelId;
@property (nonatomic, nonnull) NSString *key;
@property (nonatomic, assign) BOOL deletePermanently;
@end


@interface SCTChannelInviteKey : NSObject
@property (nonatomic, nonnull) NSString *key;
@property (nonatomic, assign) uint64_t channelId;
@property (nonatomic, nonnull) SCTMember *createdBy;
@property (nonatomic, assign) uint32_t maxUses;
@property (nonatomic, assign) uint64_t expiresAt;
@property (nonatomic, assign) BOOL revoked;
@property (nonatomic, assign) uint64_t revokedAt;
@property (nonatomic, assign) BOOL accessPriorHistory;
@property (nonatomic, assign) BOOL isPrimary;
@end

@interface SCTChannelInviteKeyResponse : NSObject
@property (nonatomic, nullable) SCTChannelInviteKey *createResponse;
@property (nonatomic, nullable) SCTChannelInviteKey *regenerateResponse;
@property (nonatomic, nullable) SCTChannelInviteKey *getInviteKeyResponse;
@property (nonatomic, nullable) NSArray<SCTChannelInviteKey *> *getInviteKeysResponse;
@property (nonatomic, nullable) NSArray<SCTChannelInviteKey *> *getRevokedResponse;
@end
#endif /* SCTTypes_h */

