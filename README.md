# virtual-microcontroller

## How to run

Build
```
cmake -S . -B build
cmake --build build
```

Run
```
./build/vmcu
```

The terminal UI shows GPIOA pin levels, register values, write history, and a
command console. Use `Ctrl+G` for help, `Ctrl+L` to clear the console, and
`Ctrl+C` to quit. The console accepts:

```
write gpio <pin> mode <input|output>
read gpio <pin> mode
write gpio <pin> <low|high>
read gpio <pin>
help
```

The trace records pin levels after each GPIO register write.

Run tests
```
./build/vmcu_tests
```

## Usage of AI:
- help wth finding libraries and their use cases
- code review
- boilerplate code (getters/setters/basic cosntructors etc)