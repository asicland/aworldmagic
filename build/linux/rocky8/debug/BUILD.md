# rocky8 debug — qmake build

## Sync module .pri from vcxproj (updates common/)

```bash
cd build/linux/common
py -3 sync_pro_from_vcxproj.py
py -3 setup_platform_wrappers.py
```

## Build

```bash
source build/linux/rocky8/build_config.sh
cd build/linux/rocky8/debug
chmod +x qmake
./qmake AWorldMagic.pro
make -j$(nproc)
```

## Output

- Libraries: `build/linux/rocky8/debug/lib/*.so`
- Executable: `build/linux/rocky8/debug/BaseLayOut/BaseLayOut`
- Intermediate: `build/linux/rocky8/debug/<TARGET>/obj/`

Shared sources: [`build/linux/common/*.pri`](../../common/).  
Stub entry: `<TARGET>/<TARGET>.pro` in this directory.
