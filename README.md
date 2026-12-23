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
