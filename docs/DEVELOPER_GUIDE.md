# 女帝 1.89 内置菜单：开发者指南

本文介绍 build154 的菜单源码组织、构建入口、原生适配和验证方法。仓库不包含游戏原始 Unity/C# 工程。

## 1. 项目边界

本仓库包含：

- 内置菜单的 Objective-C / C 源码及其 include 模块；
- ARM64 iOS 动态库构建、导入符号审计和 IPA 整合工具；
- 源码闭包、策略和包体结构检查脚本。

本仓库不包含：

- 游戏原始 IPA、原始 `UnityFramework` 或其他原版游戏二进制；
- 用户存档、签名证书、私钥、描述文件或 Apple 账户资料；
- 游戏原始 Unity/C# 工程或完整原始符号信息。


## 2. 目录结构

| 路径 | 用途 |
|---|---|
| `src/zzr.m` | 唯一 Objective-C 编译入口 |
| `src/*.h`、`src/*.inc` | 菜单、业务功能、原生适配和诊断模块；通过 `#include` 组合 |
| `build_dylib.ps1` | 编译 Objective-C、Zig 链接动态库、执行 SDK 导入审计 |
| `Build-Menu.ps1` | 从原版 IPA 编译并整合完整未签名 IPA |
| `Run-Build154-WithClipboard.ps1` | build154 Windows 一键入口，保存完整日志并复制到剪贴板 |
| `integrate.py` | 校验输入哈希，修改主程序/UnityFramework/Info.plist，加入菜单动态库 |
| `normalize.py`、`align_linkedit.py` | 动态库包装和段布局对齐 |
| `sdk_import_audit.py`、`audit_link_result.py`、`menu_policy.py` | SDK 符号解析和导入差异策略审计 |
| `tests/check_sources.py` | include 闭包、剧情运行时移除和旧接口残留检查 |
| `tests/check_menu.py` | IPA、宿主哈希、菜单标记和导入审计报告检查 |

| prepare_constants.py、verification_ranges.json | 在运行副本中从本地生成校验数据 |
| native/*.s、native/layout.json | ARM64 汇编源码与 1.89 布局 |
| assemble_native.py、tests/check_native.py | 编译原生模块，校验本次对象文件 |
| tests/check_constants.py | 校验模板与清单对应关系及异常输入 |

## 3. 验证

先按 [README](../README.md) 准备环境。构建前在仓库根目录执行以下检查。

~~~powershell
python -B tests/check_sources.py
python -B tests/check_constants.py
python -B tests/check_release_hygiene.py
~~~

一键构建自动调用 tests/check_menu.py。复验时传入 IPA 路径及同一次 runs 目录的 DYLIB_LINK_DIFF.json，保留对应的 _link_output。离线验证涉及 124 个源码文件的 include 关系、旧运行时入口、选秀符号、常量生成、宿主和打包一致性。它不保证所有功能行为正确。

## 4. 版本回归

- 使用无旧作品和有旧作品的存档副本，分别核对启动、菜单开关、选秀滚动与生成、人物编辑、月切换、普通地图与邀约、文件导入导出、槽位保存恢复、关闭重启与覆盖升级。区分游戏自带功能和已移除的作品玩法。只记录确实观察到的结果。
- 原生汇编由历史指令注释与布局还原，已逐条验证，适配范围限于指定的 1.89 原包。
- 请勿提交生成目录、游戏包、签名文件、真实存档或含个人信息的日志。


## 5. 原生代码维护

native 中 9 个功能块分别对应入口过滤、原生回调、年龄、属性、显示、上下文、同步、状态和立绘，sites.s 记录 23 处宿主调用位置。名称仅用于定位。各块内部跳转使用局部标签，外部目标按固定 1.89 布局解析。不能直接套用于其他版本。入口位置和块长度由 layout.json 指定。

修改后先在独立目录验证。原生汇编、校验数据、宿主内容和导入表均有独立比对，出现差异应核对原因。不要仅为通过检查更改哈希。生成的目标文件、清单和还原的源码副本只在 runs 中保留。
