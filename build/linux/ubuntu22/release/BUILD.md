# ubuntu22 release — qmake build

## Sync module .pri from vcxproj (updates common/)

```bash
cd build/linux/common
py -3 sync_pro_from_vcxproj.py
py -3 setup_platform_wrappers.py
```

## Build

```bash
source build/linux/ubuntu22/build_config.sh
cd build/linux/ubuntu22/release
chmod +x qmake
./qmake AWorldMagic.pro
make -j$(nproc)
```

## Output

- Libraries: `build/linux/ubuntu22/release/lib/*.so`
- Executable: `build/linux/ubuntu22/release/BaseLayOut/BaseLayOut`
- Intermediate: `build/linux/ubuntu22/release/<TARGET>/obj/`

Shared sources: [`build/linux/common/*.pri`](../../common/).  
Stub entry: `<TARGET>/<TARGET>.pro` in this directory.
