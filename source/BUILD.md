# 构建说明（完整源码）

本仓库 `source/` 是完整可编译源码：`native/`、`tools/`、`packages/PokemonLegendsArceus/`、`docs/`
（上游 igawa6/eden-duo-companions 基线 `14e09fb` 加本汉化/适配改动，2026-12-24 重建）。
只收源码，不收编译过程文件（`.gitignore` 挡构建产物）。
Ubuntu 本地文件夹与本仓库 main 一致（remote 指向本仓库，工作区干净）。
`packages/XenobladeChroniclesXDefinitiveEdition/dualscreen/manifest.json` 与
`packages/MarioAndLuigiBrothership/package.json` 是 CMake 配置时要读的，附带收录。

## 构建模块（仓库根目录执行）

环境：Android NDK 28.2.13676358、CMake + Ninja、C++20；
`EDEN_SOURCE_ROOT` 指向 Eden Duo 检出（Ubuntu 上为 `/opt/peanuts-work/eden-sdk`）。

```bash
export PATH=/opt/bananative-env/bin:$PATH
cmake -S source/native/modules -B build-native-android -G Ninja \
  -DEDEN_SOURCE_ROOT=/opt/peanuts-work/eden-sdk \
  -DCMAKE_TOOLCHAIN_FILE=/opt/peanuts-work/android-sdk/ndk/28.2.13676358/build/cmake/android.toolchain.cmake \
  -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-24 -DANDROID_STL=c++_static \
  -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DEDEN_ACNH_BUILD_DIAGNOSTICS=OFF
cmake --build build-native-android --parallel 4 --target dsmod-pokemon-legends-arceus
# 产物 build-native-android/01001F5010DFA000.so
```
