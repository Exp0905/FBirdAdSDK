#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>

#import <Foundation/Foundation.h>
#import <FBirdAdSDK/FBirdAdSDKView.h>
#import <FBirdAdSDK/FBirdAdSDKAdResponseModel.h>
//#import "FBirdAdSDKView.h"
//#import "FBirdAdSDKAdResponseModel.h"
NS_ASSUME_NONNULL_BEGIN

@class FBirdAdSDKView;
FOUNDATION_EXPORT NSErrorDomain const FBirdAdSDKErrorDomain;

typedef NS_ERROR_ENUM(FBirdAdSDKErrorDomain, FBirdAdSDKErrorCode) {
    FBirdAdSDKErrorInvalidBid = -1001,             ///< 广告数据异常，缺少Bid
    FBirdAdSDKErrorInvalidReportURL = -1002,       ///< 广告上报地址异常
    FBirdAdSDKErrorInvalidReportParameters = -1003, ///< 广告上报缺少有效 view 等宏替换依赖参数
    FBirdAdSDKErrorRequestBuildFailed = -2001,     ///< 广告请求准备失败
    FBirdAdSDKErrorNetworkFailed = -3001,          ///< 网络连接异常
    FBirdAdSDKErrorResponseInvalid = -3002,        ///< 广告响应数据异常
    FBirdAdSDKErrorResponseProcessFailed = -3003,  ///< 广告响应处理失败
    FBirdAdSDKErrorCAIDDisabled = -3006,           ///< 审核模式禁用 CAID 或请求期间审核开关发生变化
    FBirdAdSDKErrorServiceFailed = -3005,          ///< CAID 业务失败，userInfo 包含 FBirdAdSDKServiceCode
    FBirdAdSDKErrorHTTPFailed = -3004,             ///< 广告服务响应异常，接口返回code码不为200
};

/// 上报完成回调
typedef void (^FBirdAdSDKAdUrlCompletionBlock)(BOOL success, NSError * _Nullable error);

@interface FBirdAdSDKManager : NSObject

/// 初始化立即使 SDK 可用，并异步预取 CAID（复用本地缓存/合并并发请求）。
/// 回调在主线程，caidError 仅表示 CAID 预取失败，不影响广告加载；审核模式跳过预取并返回 nil。
+ (void)initializeSDKWithCompletion:(void (^ _Nullable)(NSError * _Nullable caidError))completion;
+ (BOOL)isInitialized;
/// 默认 NO，进程内共享。请在 SDK/Taku/GroMore 初始化之前设置；不会自动根据审核环境切换。
/// YES 禁用 CAID 专用采集、请求、缓存读取/写入和广告携带；保留本地成功缓存供关闭后按参数匹配复用。
+ (void)setReviewModeEnabled:(BOOL)enabled;
+ (BOOL)isReviewModeEnabled;

/// 多次请求广告
/// @param tagid 广告位 ID
/// @param caid CAID 尚未获取或采集参数不匹配时使用的标识；有效的 CAID 接口结果优先
/// @param adtype 广告类型
/// @param requestCount 请求次数，至少 1 次
/// @param completion 所有请求完成的回调
+ (void)loadAdsWithTagID:(NSString *)tagid
                   caid:(NSString *)caid
                   adtype:(int)adtype
           requestCount:(NSInteger)requestCount
             completion:(void (^)(NSArray<FBirdAdSDKAdResponseModel *> *responses, NSArray<NSError *> *errors))completion;

/// 请求广告并绑定到 View，CAID 自动使用 SDK 内与当前采集参数匹配的缓存。
/// @param tagid 广告位 ID
/// @param adtype 广告类型
/// @param requestCount 请求次数，至少 1 次
/// @param completion 单个请求完成后的回调
#pragma mark - 公有：多视图广告请求
+ (void)loadAdViewsWithTagID:(NSString *)tagid
                      adtype:(int)adtype
                requestCount:(NSInteger)requestCount
                  completion:(void (^)(NSArray<FBirdAdSDKView *> * _Nullable adViews, NSArray<NSError *> * _Nullable errors))completion;

/// 点击/曝光/跳转 上报处理
/// @param adResponse 广告 Bid 数据
/// @param view 广告展示视图
/// @param type 上报类型
/// @param clickPoint 点击坐标（相对于 view）
+ (void)reportClickWithAdResponse:(FBirdAdSDKBid *)adResponse
                             view:(UIView *)view
                          urlType:(FBirdAdSDKAdUrlType)type
                      clickPoint:(CGPoint)clickPoint
                       completion:(FBirdAdSDKAdUrlCompletionBlock _Nullable)completion;

/// 独立采集并请求 CAID：POST /api/sdk/caid，复用广告接口的 AES data 信封。
/// completion 在主线程回调；成功返回 caid/caid_version 及可选 pre_caid/pre_caid_version。
/// 使用 caid_version（兼容旧版 version）。仅 code=0 且字段有效时缓存参数快照和结果。
/// 每次调用先比较全部 13 个参数；相同则直接返回本地持久化缓存（含 App 重启后），不设时间过期限制，否则请求服务端。
/// 相同参数的并发调用合并为一次请求；广告仅携带与当前参数一致的有效缓存。
/// 失败不覆盖旧缓存；缓存损坏或参数变化时重新获取，不自动请求广告或自动刷新 CAID。
+ (void)requestCAIDWithCompletion:(void (^)(NSDictionary<NSString *, NSString *> * _Nullable info, NSError * _Nullable error))completion;

/// 获取当前 SDK 版本号
+ (NSString *)sdkVersion;
//是否获取IDFV
+(void)setCanUseIDFVState:(BOOL) canUse;

//是否获取IDFA
+(void)setCanUseIDFAState:(BOOL) canUse;

//个性化广告设置 YES=限制个性化 NO=允许个性化
+(void)setCanUseLimitPersonalAdsState:(BOOL) canUse;


@end

NS_ASSUME_NONNULL_END
