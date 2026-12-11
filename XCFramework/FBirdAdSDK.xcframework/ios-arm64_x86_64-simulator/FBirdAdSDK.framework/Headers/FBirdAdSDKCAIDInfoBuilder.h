#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/// CAID API v20260506 参数采集，可独立于广告请求使用。
@interface FBirdAdSDKCAIDInfoBuilder : NSObject
/// 返回文档原始字段名、字符串值组成的字典；审核模式返回空字典，不执行采集。
/// 不发起网络请求、不缓存、不修改广告请求；调用方负责上传和服务端加密。
/// 系统文件不可读时 sysFileTime 为空，deviceInitTime 使用协议指定占位值。
+ (NSDictionary<NSString *, NSString *> *)buildDeviceInfo;
@end

NS_ASSUME_NONNULL_END
