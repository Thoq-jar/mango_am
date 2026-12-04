# Mango Abstract Machine

This is mostly a joke project (named after my cat) so don't expect anything special.

## Usage

### Build it

```sh
cmake -B build
cmake --build build
```

### Confirm it works

```sh
./build/mpu
```

and you should see something like

```
error: usage: mpu <rom>
       mpu as <source> [-o <output>]
```

### Assembling file

```sh
./build/mpu as <file.mas> [-o file.rom]
```

### Running a rom

```sh
./build/mpu <file.rom>
```

### For more info, see the [docs](docs/first_program.md) or the [examples](examples) to figure it out yourself.

## License

> (c) 2026 Thoq.

This project uses the [MIT license](https://opensource.org/license/MIT).

See the [LICENSE](LICENSE) for more details.
