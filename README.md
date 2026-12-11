# FBirdAdSDK iOS 二进制发行包

版本：1.4.4。最低 iOS 13.0。

1.4.4 构建说明：使用 Xcode 15.4 编译。真机 arm64 最低 iOS 13.0；模拟器 x86_64 最低 iOS 13.0，模拟器 arm64 最低 iOS 14.0。Demo 最低 iOS 15。旧系统真机上的广告加载、展示和统计仍需联调验证。

同一个静态 `FBirdAdSDK.xcframework` 包含 FBird 广告核心、Taku adapter 与 GroMore adapter，不包含官方聚合 SDK 的实现或资源。

## 1.4.4 更新

- 新增核心初始化、宿主审核开关、自动 CAID 与参数不变时持续有效的本地缓存。
- 广告请求统一为 `/api/sdk/request`，CAID 为 `/api/sdk/caid`，沿用 AES 协议。
- `loadAdViewsWithTagID:adtype:requestCount:completion:` 不再接收外部 CAID。
- 普通模板实际可见后才回调展示和发送常规曝光；点击跳转不等待监测响应。
- 双聚合由宿主比价，仅展示胜出广告；两侧共用宿主隐私设置。

已知限制：关闭后不要复用开屏/插屏对象；部分跳过/摇动/确认退出事件和聚合失败映射仍存在差异。详见 Release 附件中的 1.4.4 接入文档。旧系统真机和真实投放尚未完成本次验证。

## 1.4.3 激励视频修复

- 预加载只准备素材，实际展示后按播放进度累计奖励时间；暂停、退后台不计时。
- 提前退出或播放失败不发有效奖励，达标后只回调一次。
- 领奖后停止视频并展示素材大图（无大图时使用封面），广告由用户主动关闭。
- GroMore / Taku 奖励桥接增加展示、关闭及失败状态校验。

## CocoaPods

在本发行目录已提交到 GitHub 且创建 `1.4.4` 标签后，宿主添加：

```ruby
platform :ios, '13.0'
use_frameworks!

target 'YourApp' do
  pod 'FBirdAdSDK', :git => 'https://github.com/Exp0905/FBirdAdSDK.git', :tag => '1.4.4'
  # 使用 Taku 时添加：
  # pod 'AnyThinkiOS', '6.6.20'
  # 使用 GroMore 时添加：
  # pod 'Ads-CN/BUAdSDK', '7.8.1.3'
  # pod 'Ads-CN/BUAdLive-Framework', '7.8.1.3'
  # pod 'Ads-CN/CSJMediation', '7.8.1.3'
end
```

执行 `pod install` 后打开宿主的 `.xcworkspace`。

Podspec 自动添加 SDK、资源、`-ObjC` 和可选平台符号配置。
仅使用 FBird 核心时不需要安装聚合 SDK。官方 SDK 必须在 App 启动时已链接。

## 手动集成

1. 链接 `XCFramework/FBirdAdSDK.xcframework`，选择 Do Not Embed。
2. 将 `Resources/FBirdAdSDKBundle.bundle` 加入 Copy Bundle Resources。
3. 将 `FBirdAdSDKOptionalDependencies.xcconfig` 包含到宿主构建配置中，保留完整 OTHER_LDFLAGS。
4. 按需添加官方 Taku 或 GroMore SDK 及其资源。
5. 链接 UIKit、Foundation、AVFoundation、CoreTelephony、CoreMotion、SystemConfiguration 等系统框架。

手动接入 GroMore 7.8 系列时，还需链接 SpriteKit.framework；CocoaPods 会自动配置。

## API

```objc
#import <FBirdAdSDK/FBirdAdSDK.h>

[FBirdAdSDKManager setCanUseIDFAState:YES];
[FBirdAdSDKManager setCanUseIDFVState:YES];
[FBirdAdSDKManager setCanUseLimitPersonalAdsState:NO];
```

隐私选项应在请求前按宿主的授权状态设置。SDK 通过 `FBirdAdSDKManager` 加载广告，公开接口见 framework 的 Headers。

本仓库仅发布二进制、公开接口声明、资源和集成配置，不包含 SDK 或 adapter 实现源码，也不包含开发工程和开发仓库历史。
