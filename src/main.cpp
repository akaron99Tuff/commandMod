2026-12-16T12:30:26.7639798Z ##[group]Run geode-sdk/build-geode-mod@main
with:
  build-config: RelWithDebInfo
  export-pdb: true
  combine: true
  sdk: v6.1.0
  target: Android64
  cli: latest
  path: ./
  bindings: geode-sdk/bindings
  android-min-sdk: 23
  ccache-variant: default
  use-cpm-cache: true
  export-debug: false
  use-lto: true
  bundle-pdb: false
  export-symbols: false
##[start-action display=Detect platform;id=__geode-sdk_build-geode-mod.platform]
Run DEFAULT_TARGET=Win64
##[end-action id=__geode-sdk_build-geode-mod.platform;outcome=success;conclusion=success;duration_ms=30]
##[start-action display=Download custom sccache;id=__geode-sdk_build-geode-mod.__robinraju_release-downloader]
##[end-action id=__geode-sdk_build-geode-mod.__robinraju_release-downloader;outcome=skipped;conclusion=skipped;duration_ms=0]
##[start-action display=Setup custom sccache;id=__geode-sdk_build-geode-mod.__run]
##[end-action id=__geode-sdk_build-geode-mod.__run;outcome=skipped;conclusion=skipped;duration_ms=0]
##[start-action display=Setup sccache;id=__geode-sdk_build-geode-mod.__hendrikmuhs_ccache-action]
Run hendrikmuhs/ccache-action@v1.2.23
Install sccache
Restore cache
Configure sccache, linux
##[end-action id=__geode-sdk_build-geode-mod.__hendrikmuhs_ccache-action;outcome=success;conclusion=success;duration_ms=3581]
##[start-action display=Setup CPM Cache;id=__geode-sdk_build-geode-mod.__actions_cache]
Run actions/cache@v6
Cache hit for: cpm-android64-v1-bac95816d119adc1200ceb1b7f531b665e3c18aab1ab529a83356ffce5fbb53e
Received 6011695 of 6011695 (100.0%), 5.8 MBs/sec
Cache Size: ~6 MB (6011695 B)
/usr/bin/tar -xf /home/runner/work/_temp/6dd302af-20cd-48ee-9287-df03c0d59073/cache.tzst -P -C /home/runner/work/commandMod/commandMod --use-compress-program unzstd
Cache restored successfully
Cache restored from key: cpm-android64-v1-bac95816d119adc1200ceb1b7f531b665e3c18aab1ab529a83356ffce5fbb53e
##[end-action id=__geode-sdk_build-geode-mod.__actions_cache;outcome=success;conclusion=success;duration_ms=1819]
##[start-action display=Install Ninja;id=__geode-sdk_build-geode-mod.__run_2]
Run curl -L https://github.com/ninja-build/ninja/releases/latest/download/ninja-linux.zip -o ninja.zip
  % Total    % Received % Xferd  Average Speed  Time    Time    Time   Current
                                 Dload  Upload  Total   Spent   Left   Speed

  0      0   0      0   0      0      0      0                              0
  0      0   0      0   0      0      0      0                              0
  0      0   0      0   0      0      0      0                              0

  0      0   0      0   0      0      0      0                              0
  0      0   0      0   0      0      0      0                              0
  0      0   0      0   0      0      0      0                              0

  0      0   0      0   0      0      0      0                              0
100 130.8k 100 130.8k   0      0 666.4k      0                              0
100 130.8k 100 130.8k   0      0 666.3k      0                              0
100 130.8k 100 130.8k   0      0 666.2k      0                              0

7-Zip 26.00 (x64) : Copyright (c) 1999-2026 Igor Pavlov : 2026-02-12
 64-bit locale=C.UTF-8 Threads:4 OPEN_MAX:65536, ASM

Scanning the drive for archives:
1 file, 134040 bytes (131 KiB)

Extracting archive: ninja.zip
--
Path = ninja.zip
Type = zip
Physical Size = 134040

Everything is Ok

Size:       290928
Compressed: 134040
##[end-action id=__geode-sdk_build-geode-mod.__run_2;outcome=success;conclusion=success;duration_ms=672]
##[start-action display=Install dump_syms;id=__geode-sdk_build-geode-mod.__run_3]
##[end-action id=__geode-sdk_build-geode-mod.__run_3;outcome=skipped;conclusion=skipped;duration_ms=0]
##[start-action display=Update LLVM (Windows);id=__geode-sdk_build-geode-mod.__run_4]
##[end-action id=__geode-sdk_build-geode-mod.__run_4;outcome=skipped;conclusion=skipped;duration_ms=0]
##[start-action display=Download bindings repo;id=__geode-sdk_build-geode-mod.__actions_checkout]
##[end-action id=__geode-sdk_build-geode-mod.__actions_checkout;outcome=skipped;conclusion=skipped;duration_ms=0]
##[start-action display=Setup bindings enviroment;id=__geode-sdk_build-geode-mod.__run_5]
##[end-action id=__geode-sdk_build-geode-mod.__run_5;outcome=skipped;conclusion=skipped;duration_ms=0]
##[start-action display=Setup CLI;id=__geode-sdk_build-geode-mod.__geode-sdk_cli]
Run geode-sdk/cli/.github/actions/setup@main
##[start-action display=Detect platform;id=__geode-sdk_build-geode-mod.__geode-sdk_cli.platform]
Run if [ "$RUNNER_OS" = "Linux" ]; then
##[end-action id=__geode-sdk_build-geode-mod.__geode-sdk_cli.platform;outcome=success;conclusion=success;duration_ms=9]
##[start-action display=Download;id=__geode-sdk_build-geode-mod.__geode-sdk_cli.__robinraju_release-downloader]
Run robinraju/release-downloader@v1.13
Fetching latest release for repo geode-sdk/cli
(node:2605) [DEP0169] DeprecationWarning: `url.parse()` behavior is not standardized and prone to errors that have security implications. Use the WHATWG URL API instead. CVEs are not issued for `url.parse()` vulnerabilities.
(Use `node --trace-deprecation ...` to show where the warning was created)
Found latest release version: v4.0.2
Downloading file: geode-cli-v4.0.2-linux.zip to: /home/runner/work/commandMod/commandMod/my-epic-geode-cli
Downloaded geode-cli-v4.0.2-linux.zip (10463576 bytes)
Done: /home/runner/work/commandMod/commandMod/my-epic-geode-cli/geode-cli-v4.0.2-linux.zip
##[end-action id=__geode-sdk_build-geode-mod.__geode-sdk_cli.__robinraju_release-downloader;outcome=success;conclusion=success;duration_ms=760]
##[start-action display=Setup;id=__geode-sdk_build-geode-mod.__geode-sdk_cli.__run]
Run 7z x "my-epic-geode-cli/*-linux.zip" -omy-epic-geode-cli

7-Zip 26.00 (x64) : Copyright (c) 1999-2026 Igor Pavlov : 2026-02-12
 64-bit locale=C.UTF-8 Threads:4 OPEN_MAX:65536, ASM

Scanning the drive for archives:
1 file, 10463576 bytes (10219 KiB)

Extracting archive: my-epic-geode-cli/geode-cli-v4.0.2-linux.zip
--
Path = my-epic-geode-cli/geode-cli-v4.0.2-linux.zip
Type = zip
Physical Size = 10463576

Everything is Ok

Size:       29976608
Compressed: 10463576
##[end-action id=__geode-sdk_build-geode-mod.__geode-sdk_cli.__run;outcome=success;conclusion=success;duration_ms=164]
##[end-action id=__geode-sdk_build-geode-mod.__geode-sdk_cli;outcome=success;conclusion=success;duration_ms=943]
##[start-action display=Setup Geode SDK;id=__geode-sdk_build-geode-mod.__run_6]
Run export CLI_PROFILE="/home/runner/work/commandMod/commandMod/cli-profile"
| Done | A new profile named 'GithubActions' has been created
| Info | Downloading SDK
| Info | Enumerating objects: 64269, done.
Counting objects:  33% (1/3)
Counting objects:  66% (2/3)
Counting objects: 100% (3/3)
Countin| Info | g objects: 100% (3/3), done.
Compressing objects:  33% (1/3)
Compressing objects:  66% (2/3)
| Info | Compressing objects: 100% (3/3)
| Info | Compressing objects: 100% (3/3), done.
| Info | Total 64269 (delta 0), reused 0 (delta 0), pack-reused 64266 (from 2)
| Info | Set GEODE_SDK environment variable automatically
| Info | Updating head
| Done | Updated head to v6.1.0
| Done | Successfully installed SDK
| Info | Please restart your command line to have the GEODE_SDK enviroment variable set.
| Info | Use `geode sdk install-binaries` to install pre-built binaries
| Info | Switching to v6.1.0
| Info | Updating SDK
| Info | Updating head
| Info | Switched to v6.1.0
| Done | Successfully updated SDK.
| Info | Installing binaries for 6.1.0
| Info | Found binaries for platform "android64"
| Info | Downloading
| Done | Binaries installed
##[end-action id=__geode-sdk_build-geode-mod.__run_6;outcome=success;conclusion=success;duration_ms=13732]
##[start-action display=Run CMake and build;id=__geode-sdk_build-geode-mod.build]
Run mkdir -p $HOME/.cache
-- The C compiler identification is Clang 21.0.0
-- The CXX compiler identification is Clang 21.0.0
-- Detecting C compiler ABI info
-- Detecting C compiler ABI info - done
-- Check for working C compiler: /usr/local/lib/android/sdk/ndk/29.0.14206865/toolchains/llvm/prebuilt/linux-x86_64/bin/clang - skipped
-- Detecting C compile features
-- Detecting C compile features - done
-- Detecting CXX compiler ABI info
-- Detecting CXX compiler ABI info - done
-- Check for working CXX compiler: /usr/local/lib/android/sdk/ndk/29.0.14206865/toolchains/llvm/prebuilt/linux-x86_64/bin/clang++ - skipped
-- Detecting CXX compile features
-- Detecting CXX compile features - done
-- Version: 6.1.0
-- No override path for bindings provided, using CPM to clone default. If you would like to use a separate clone of the bindings repo (for example in order to be able to efficiently change and contribute new bindings) then set GEODE_BINDINGS_REPO_PATH to where you have cloned the repository (system environment variables are supported).
-- CPM: Adding package bindings@ (main)
-- Populating bindings
-- Configuring done (0.1s)
-- Generating done (0.0s)
-- Build files have been written to: /home/runner/work/commandMod/commandMod/build/_deps/bindings-subbuild
[1/9] Creating directories for 'bindings-populate'
[1/9] Performing download step (git clone) for 'bindings-populate'
Cloning into 'bindings-src'...
Already on 'main'
Your branch is up to date with 'origin/main'.
[2/9] Performing update step for 'bindings-populate'
-- Fetching latest from the remote origin
[3/9] No patch step for 'bindings-populate'
[5/9] No configure step for 'bindings-populate'
[6/9] No build step for 'bindings-populate'
[7/9] No install step for 'bindings-populate'
[8/9] No test step for 'bindings-populate'
[9/9] Completed 'bindings-populate'
-- Looking for ccache/sccache
-- Looking for ccache/sccache - detecting variant
Using sccache with Clang, PCH will be enabled.
-- Looking for ccache/sccache - detected sccache
-- Pre-compiled headers - ON
-- Found Geode CLI: /home/runner/work/commandMod/commandMod/my-epic-geode-cli/geode (version 4.0.2)
-- Found Git: /usr/bin/git (found version "2.56.1")
-- CPM: Adding package result@1668 (1668d22 at /home/runner/work/commandMod/commandMod/cpm-cache/result/9983)
-- CPM: Adding package json@4.1.0 (v4.1.0 at /home/runner/work/commandMod/commandMod/cpm-cache/json/f358)
-- CPM: Adding package nontype_functional@6 (6d1d08c at /home/runner/work/commandMod/commandMod/cpm-cache/nontype_functional/aaa0)
-- {fmt} version: 12.2.0
-- Build type: RelWithDebInfo
-- Performing Test HAS_NULLPTR_WARNING
-- Performing Test HAS_NULLPTR_WARNING - Success
-- CPM: Adding package fmt@12.2.0 (12.2.0 at /home/runner/work/commandMod/commandMod/cpm-cache/fmt/73a7)
-- CPM: Adding package asp2@1.6.4 (v1.6.4 at /home/runner/work/commandMod/commandMod/cpm-cache/asp2/9972)
-- Arc features: time
-- CPM: Adding package arc@1.6.6 (v1.6.6 at /home/runner/work/commandMod/commandMod/cpm-cache/arc/e5fc)
-- CPM: Adding package TulipHook@3.1.16 (v3.1.16 at /home/runner/work/commandMod/commandMod/cpm-cache/tuliphook/7dbf)
-- Performing Test SUPPORTS_W_NO_EVERYTHING
-- Performing Test SUPPORTS_W_NO_EVERYTHING - Success
Set SKIP_BUILDING_CODEGEN to OFF to force codegen to build locally.
-- Downloading Codegen
-- Downloading Codegen - success
-- Skipping building Codegen
-- Running Codegen
'/home/runner/work/commandMod/commandMod/build/bindings/codegen/Codegen' 'Android64' '/home/runner/work/commandMod/commandMod/build/_deps/bindings-src/bindings/2.2091' '/home/runner/work/commandMod/commandMod/build/bindings/bindings'
-- Setting up commandsMod
-- Mod akaron99.commandsmod is compiling for Geode version 6.1.0
-- Mod akaron99.commandsmod is compiling for Geometry Dash version 2.2091
-- Skipping installing commandsMod
-- Configuring done (21.1s)
-- Generating done (0.2s)
-- Build files have been written to: /home/runner/work/commandMod/commandMod/build
[0/2] Re-checking globbed directories...
[1/33] Building CXX object _deps/fmt-build/CMakeFiles/fmt.dir/src/os.cc.o
[2/33] Building CXX object _deps/fmt-build/CMakeFiles/fmt.dir/src/format.cc.o
[3/33] Building CXX object _deps/arc-build/CMakeFiles/arc.dir/Unity/unity_0_cxx.cxx.o
[4/33] Building CXX object _deps/asp2-build/CMakeFiles/asp.dir/Unity/unity_0_cxx.cxx.o
[5/33] Linking CXX static library _deps/fmt-build/libfmt.a
[6/33] Linking CXX static library _deps/asp2-build/libasp.a
[7/33] Linking CXX static library _deps/arc-build/libarc.a
[8/33] Running Codegen
[9/33] Building CXX object bindings/CMakeFiles/GeodeBindings.dir/Unity/unity_17_cxx.cxx.o
[10/33] Building CXX object bindings/CMakeFiles/GeodeBindings.dir/Unity/unity_13_cxx.cxx.o
[11/33] Building CXX object bindings/CMakeFiles/GeodeBindings.dir/Unity/unity_15_cxx.cxx.o
[12/33] Building CXX object bindings/CMakeFiles/GeodeBindings.dir/Unity/unity_16_cxx.cxx.o
[13/33] Building CXX object bindings/CMakeFiles/GeodeBindings.dir/Unity/unity_14_cxx.cxx.o
[14/33] Building CXX object bindings/CMakeFiles/GeodeBindings.dir/Unity/unity_11_cxx.cxx.o
[15/33] Building CXX object bindings/CMakeFiles/GeodeBindings.dir/Unity/unity_10_cxx.cxx.o
[16/33] Building CXX object bindings/CMakeFiles/GeodeBindings.dir/Unity/unity_12_cxx.cxx.o
[17/33] Building CXX object bindings/CMakeFiles/GeodeBindings.dir/Unity/unity_9_cxx.cxx.o
[18/33] Building CXX object bindings/CMakeFiles/GeodeBindings.dir/Unity/unity_8_cxx.cxx.o
[19/33] Building CXX object bindings/CMakeFiles/GeodeBindings.dir/Unity/unity_7_cxx.cxx.o
[20/33] Building CXX object bindings/CMakeFiles/GeodeBindings.dir/Unity/unity_6_cxx.cxx.o
[21/33] Building CXX object bindings/CMakeFiles/GeodeBindings.dir/Unity/unity_5_cxx.cxx.o
[22/33] Building CXX object bindings/CMakeFiles/GeodeBindings.dir/Unity/unity_4_cxx.cxx.o
[23/33] Building CXX object bindings/CMakeFiles/GeodeBindings.dir/Unity/unity_3_cxx.cxx.o
[24/33] Building CXX object bindings/CMakeFiles/GeodeBindings.dir/Unity/unity_1_cxx.cxx.o
[25/33] Building CXX object bindings/CMakeFiles/GeodeBindings.dir/Unity/unity_2_cxx.cxx.o
[26/33] Building CXX object bindings/CMakeFiles/GeodeBindings.dir/Unity/unity_0_cxx.cxx.o
[27/33] Linking CXX static library bindings/libGeodeBindings.a
[28/33] Building CXX object CMakeFiles/commandsMod.dir/cmake_pch.hxx.pch
[29/33] Building CXX object CMakeFiles/commandsMod.dir/geode-sdk-clone/entry.cpp.o
[30/33] Building CXX object CMakeFiles/commandsMod.dir/src/main.cpp.o
FAILED: [code=1] CMakeFiles/commandsMod.dir/src/main.cpp.o 
/usr/local/bin/sccache /usr/local/lib/android/sdk/ndk/29.0.14206865/toolchains/llvm/prebuilt/linux-x86_64/bin/clang++ --target=aarch64-none-linux-android23 --sysroot=/usr/local/lib/android/sdk/ndk/29.0.14206865/toolchains/llvm/prebuilt/linux-x86_64/sysroot -DARC_FEATURE_TIME=1 -DGEODE_COMP_GD_VERSION=22091 -DGEODE_GD_VERSION=2.2091 -DGEODE_GD_VERSION_STRING=\"2.2091\" -DGEODE_MOD_ID=\"akaron99.commandsmod\" -DMAT_JSON_DYNAMIC=1 -DPROJECT_NAME=commandsMod -DcommandsMod_EXPORTS -I/home/runner/work/commandMod/commandMod/geode-sdk-clone/loader/include -I/home/runner/work/commandMod/commandMod/geode-sdk-clone/loader/include/Geode/cocos/include -I/home/runner/work/commandMod/commandMod/geode-sdk-clone/loader/include/Geode/cocos/extensions -I/home/runner/work/commandMod/commandMod/geode-sdk-clone/loader/include/Geode/fmod -isystem /home/runner/work/commandMod/commandMod/build/bindings/bindings -isystem /home/runner/work/commandMod/commandMod/build/_deps/bindings-src/bindings/include -isystem /home/runner/work/commandMod/commandMod/cpm-cache/fmt/73a7/include -isystem /home/runner/work/commandMod/commandMod/cpm-cache/tuliphook/7dbf/include -isystem /home/runner/work/commandMod/commandMod/cpm-cache/result/9983/include -isystem /home/runner/work/commandMod/commandMod/cpm-cache/json/f358/include -isystem /home/runner/work/commandMod/commandMod/cpm-cache/nontype_functional/aaa0/include -isystem /home/runner/work/commandMod/commandMod/cpm-cache/asp2/9972/include -isystem /home/runner/work/commandMod/commandMod/cpm-cache/arc/e5fc/include -g -DANDROID -fdata-sections -ffunction-sections -funwind-tables -fstack-protector-strong -no-canonical-prefixes -D_FORTIFY_SOURCE=2 -Wformat -Werror=format-security   -O2 -g -DNDEBUG -std=gnu++23 -flto=thin -fPIC -fvisibility=hidden -Werror=return-type -ffunction-sections -fdata-sections -fdeclspec -Winvalid-pch -Xclang -include-pch -Xclang /home/runner/work/commandMod/commandMod/build/CMakeFiles/commandsMod.dir/cmake_pch.hxx.pch -Xclang -include -Xclang /home/runner/work/commandMod/commandMod/build/CMakeFiles/commandsMod.dir/cmake_pch.hxx -MD -MT CMakeFiles/commandsMod.dir/src/main.cpp.o -MF CMakeFiles/commandsMod.dir/src/main.cpp.o.d -o CMakeFiles/commandsMod.dir/src/main.cpp.o -c /home/runner/work/commandMod/commandMod/src/main.cpp
/home/runner/work/commandMod/commandMod/src/main.cpp:98:17: error: expected '}'
   98 |             m_dr
      |                 ^
/home/runner/work/commandMod/commandMod/src/main.cpp:19:36: note: to match this '{'
   19 | class CommandsPopup : public Popup {
      |                                    ^
/home/runner/work/commandMod/commandMod/src/main.cpp:98:13: error: use of undeclared identifier 'm_dr'
   98 |             m_dr
      |             ^
/home/runner/work/commandMod/commandMod/src/main.cpp:98:17: error: expected '}'
   98 |             m_dr
      |                 ^
/home/runner/work/commandMod/commandMod/src/main.cpp:97:25: note: to match this '{'
   97 |         if (m_dragging) {
      |                         ^
/home/runner/work/commandMod/commandMod/src/main.cpp:98:17: error: expected '}'
   98 |             m_dr
      |                 ^
/home/runner/work/commandMod/commandMod/src/main.cpp:96:64: note: to match this '{'
   96 |     void ccTouchEnded(CCTouch* touch, CCEvent* event) override {
      |                                                                ^
/home/runner/work/commandMod/commandMod/src/main.cpp:98:17: error: expected ';' after class
   98 |             m_dr
      |                 ^
      |                 ;
5 errors generated.
ninja: build stopped: subcommand failed.
Process completed with exit code 1.
##[end-action id=__geode-sdk_build-geode-mod.build;outcome=failure;conclusion=failure;duration_ms=46007]
##[start-action display=Upload artifacts;id=__geode-sdk_build-geode-mod.__actions_upload-artifact]
##[end-action id=__geode-sdk_build-geode-mod.__actions_upload-artifact;outcome=skipped;conclusion=skipped;duration_ms=0]