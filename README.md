# jsonfmt-c

A fast, zero-dependency **C11** streaming JSON pretty-printer, minifier, and structural bracket validator CLI. Reads from files or `stdin` for Unix pipelines.

## Features
- Streaming single-pass formatter with minimal memory footprint
- Pretty-print mode with configurable indentation (`-i 2`, `-i 4`)
- Minify mode (`-m` / `--minify`)
- Structural error detection for unclosed strings and mismatched brackets

## Build & Usage
```bash
make
echo '{"name":"jsonfmt","fast":true,"tags":["c","cli"]}' | ./jsonfmt
./jsonfmt -m input.json
```

## License
MIT
