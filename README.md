# Tine Programming Language

A small, educational compiler and interpreter written in C.

## Building
```bash
cmake -S . -B cmake-build-debug
cmake --build cmake-build-debug
```

## Running
```bash
# Show help
./cmake-build-debug/tine help

# Run a program (Phase 4+)
./cmake-build-debug/tine run examples/hello.tine

# Start REPL (Phase 5+)
./cmake-build-debug/tine repl
```

## Testing
```bash
./cmake-build-debug/tine_tests
```

## Project Status

- [x] Phase 0: Project skeleton
- [ ] Phase 1: Lexer
- [ ] Phase 2: Parser
- [ ] Phase 3: Semantic analysis
- [ ] Phase 4: Tree-walk interpreter
- [ ] Phase 5: REPL
- [ ] Phase 6: IR design
- [ ] Phase 7: Bytecode VM
- [ ] Phase 8: Code generation

## License

Educational project - use freely.