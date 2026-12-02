# rocky8 release — qmake build

## Sync module .pri from vcxproj (updates common/)

```bash
cd build/linux/common
py -3 sync_pro_from_vcxproj.py
py -3 setup_platform_wrappers.py
```

## Build

```bash
source build/linux/rocky8/build_config.sh
cd build/linux/rocky8/release
chmod +x qmake
./qmake AWorldMagic.pro
make -j$(nproc)
```

## Output

- Libraries: `build/linux/rocky8/release/lib/*.so`
- Executable: `build/linux/rocky8/release/BaseLayOut/BaseLayOut`
- Intermediate: `build/linux/rocky8/release/<TARGET>/obj/`

Shared sources: [`build/linux/common/*.pri`](../../common/).  
Stub entry: `<TARGET>/<TARGET>.pro` in this directory.

## Runtime / RPATH verification

rocky8 release embeds RUNPATH via [`awm_runtime_rpath.pri`](awm_runtime_rpath.pri) when gcc/third-party dirs exist, plus paths from [`awm_common_base.pri`](../../common/awm_common_base.pri) (mode `lib/`, Qt prefix). Rebuild after changing RPATH settings:

```bash
source build/linux/rocky8/build_config.sh
cd build/linux/rocky8/release
./qmake AWorldMagic.pro
make -j$(nproc)
```

Check embedded paths:

```bash
readelf -d BaseLayOut/BaseLayOut | grep -E 'RPATH|RUNPATH'
readelf -d lib/libKactusAPI.so | grep -E 'RPATH|RUNPATH'
```
