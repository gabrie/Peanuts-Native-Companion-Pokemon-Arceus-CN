# 宝可梦传说 阿尔宙斯 下屏伴随程序（汉化版）

Peanuts Native / Eden Duo 双屏伴随程序，适配 Lite+ 4:3 下屏全屏（1280×960）。
游戏：Pokémon Legends: Arceus，TitleID `01001F5010DFA000`，游戏版本 1.1.1。
伴随程序版本 1.0.4，基于官方 igawa6/eden-duo-companions 1.0.2 适配汉化。

## 汉化说明

- 宝可梦名、道具、招式、属性、性格、图鉴说明、任务文本等全部走游戏官方简体中文文本表（`Simp_Chinese`），名词为官方译名。
- 硬编码界面字符串约 80 条按官方游戏内用词翻译。
- 中文走系统简体字体渲染；全屏布局保持官方宽屏布局等比缩放至 1280×960。

## 安装

还原成品包后，把 zip 放到掌机 `Download/Companion/`，在 Peanuts 里点 Install 安装：

```sh
cat 01001F5010DFA000-PokemonLegendsArceus-1.0.4.dsmod.zip.b64.part0 | base64 -d > 01001F5010DFA000-PokemonLegendsArceus-1.0.4.dsmod.zip
```

成品包：`01001F5010DFA000-PokemonLegendsArceus-1.0.4.dsmod.zip`，845837 字节，sha256 `8998ac07fa7d33ea830ce51c8afb39f4b6607e391016d30d9eff37e4b6c34ff0`。

## 源码说明

`source/` 是汉化用的补丁脚本（翻译表、字体、断行、打包）。改过的模块完整源码未随附（构建目录已清理），只有成品包和补丁脚本。

## 许可

GPL-3.0，见 LICENSE。基于 igawa6/eden-duo-companions 官方包修改。

## 遇到的问题与解决（2026-12-23 补记）

- **文本不在 manifest 里**：8 个页面（地图/宝可梦/图鉴/包包/任务/设置/战斗/版本页）的动态文本是模块运行时读游戏 `bin/message/English/` 文本表。改模块把 45 处读取点切到游戏官方简体中文表 `Simp_Chinese`（romfs 实测 common/script 文件数与英文一致），宝可梦名、道具、招式、属性、性格、图鉴说明、任务文本全走官方译名；带字美术 `_eng.arc` 改 `_sch.arc` 共 8 处（romfs 实测存在）。
- **硬编码界面字符串**约 80 条（设置项、战斗、图鉴排序、状态等）按官方游戏内用词翻译；身高体重改米/千克；语序翻转（「还差 n」「进行中 n」）；中文逐字断行修了 4 处换行逻辑（`source/patch_wrap.py`）。残留英文只有 Lv./No./HP/PP（官方中文版保留）。
- **字体缺简体字**：游戏自带日文字体缺简体字形。改走系统简体字体（sysfont zh-cn org+ext，宿主支持、固件已导入）按需光栅化中文，游戏字体兜底；manifest 中文 glyph 打进宿主图集。修前中文昵称会被吞，修后正常（`source/patch_font.py`）。
- **全屏布局**：官方包是 1240×1080 + 1440×1080 宽屏布局，宿主不认 `canvas_wide` 键。把宽屏布局设为默认并等比缩到 1280×960（640 个 rect 全有宽屏坐标），适配版 1.0.3 模块字节未动；汉化版 1.0.4 在此布局上改模块。
- **存疑译法**（自创或待官方核对）：投掷栏、条目、能力、冻伤/睡意、进行中、包包页签「道具」。
- **代码修改存档**：补丁脚本在 `source/`（translate/patch_font/patch_wrap/package）。改过的模块完整源码未随附——构建目录清理时未保留，这是缺口；重做需按上述脚本对官方最新源码重新打补丁。


## 完整源码重建（2026-12-24）

此前本地源码文件夹已删，仓库只有成品包和部分改动记录。现按官方源码
（igawa6/eden-duo-companions 基线 `14e09fb`，与交付版 1.0.4 的官方基线一致）
加本汉化/适配改动记录重建完整源码：`source/` 下含 `native/`、`tools/`、
`packages/PokemonLegendsArceus/`、`docs/`，只收源码、不收编译过程文件。
构建命令见 `source/BUILD.md`，克隆后按命令可直接编译出 `01001F5010DFA000.so`（已实测）。
重建产物功能与交付版一致，逐字节不保证相同。
Ubuntu 本地源码文件夹与本仓库 main 一致。
