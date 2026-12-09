# TOTOPO STRIKE!

## Compilar y ejecutar

```bash
git clone https://github.com/1meseguer/poo-juego.git
cd poo-juego
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

`cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Debug`

Ejecutar:

- Windows (MinGW): `.\build\totopo_strike.exe`
- Linux / macOS: `./build/totopo_strike`
