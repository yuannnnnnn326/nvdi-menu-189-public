# 1.89 · 奏折内置菜单

**build154 公开源码版**

从此仓库的完整检出目录和单独保存的原始 IPA 构建。只需提供原包及本机工具路径，原生适配由 [ARM64 源码](native/) 在本机编译。无需旧整合包、单独补丁、预编译动态库或历史提交。仓库不提供游戏安装包、SDK、签名材料或存档。

## 在 Windows 上使用

准备 Python 3.11 或更新版本、完整 Zig 0.13.0 发行目录、iPhoneOS16.5.sdk。打开仓库根目录的 PowerShell，替换下列本机路径。输出文件名不能已存在。

~~~powershell
python -m pip install -r requirements.txt
.\Build-Menu.ps1 -SourceIPA 'D:\input\original.ipa' -Zig 'D:\tools\zig\zig.exe' -SDK 'D:\tools\iPhoneOS16.5.sdk' -OutputIPA 'D:\output\menu-154.ipa'
~~~

输入仅支持 SHA-256 为 b9b3e173420819de8b3081d6ca8226b0334b51d35841cdf89d32b98fc7aa4aa2 的原始 1.89 IPA。生成未签名 IPA，应用标识为 local.zouzhe.nvdi189.test1c。未验证签名安装、覆盖更新或存档兼容。请使用隔离设备与备份副本进行实机验收。

## 构建与开发资料

- [长期整合与交接说明](INTEGRATION.md) · 包含当前版本证据、排错方法和下一步。
- [开发指南](docs/DEVELOPER_GUIDE.md) · 包含模块入口、离线测试和公开前检查。
- [一键构建](Build-Menu.ps1) 默认不写剪贴板。需要向协作者粘贴构建日志时可使用 [带剪贴板的入口](Run-Build154-WithClipboard.ps1)，先核对日志中的个人路径。

此版本保留普通内置菜单，不包含旧作品目录和剧情 DLC 运行时。build154 已获项目维护者验收。覆盖安装和存档兼容性取决于实际安装环境，请保留备份。

本仓库未附开源许可证，未声明额外的再分发许可。
