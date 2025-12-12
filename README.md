# Minishell

Minishell is a compact Unix shell built in C as part of the Codam (42 Network) curriculum.  
The goal was to rebuild the core mechanics of a command-line interface — parsing, process control, redirections, and environment management.

---

## 📚 What Minishell Does

Minishell supports a focused set of features that mirror real shell behaviour:

- Interactive prompt and command execution  
- Quoting and environment variable expansion  
- Pipelines and I/O redirections (`|`, `<`, `>`, `>>`, `<<`)  
- Execution of external programs via `execve`  
- A complete set of required built-ins:
  - `echo`, `cd`, `pwd`, `export`, `unset`, `env`, `exit`
- Graceful signal handling (`CTRL+C`, `CTRL+D` and `CTRL+\`)  
- Consistent exit status handling across processes  
- Wildcards `*` for the current working directory
- Command chaining with logical operators (`&&`, `||`) and parenthesis for priorities

These features together create a minimal but coherent shell experience.

---

## 👥 Team

Project built by a team of two students at Codam (42 Network): [me](https://github.com/ILeXeIR) and [@Rikkopanda](https://github.com/Rikkopanda)

We divided it into two parts:
- **Parser** ([@Rikkopanda](https://github.com/Rikkopanda)): Tokenization, syntax rules, wildcards, expansion
- **Executor** (Me): Process orchestration, pipelines, redirections, built-ins, environment variables

---

## 🧩 My Contribution

I designed and implemented the **execution** layer, focusing on:

- **Process flow:** Forking, piping, and coordinating child processes.  
- **Redirection engine:** Managing file descriptors with precise error handling.  
- **Built-in commands:** Executing them in the correct context  
- **Integration with the parser:** Ensuring the structure converted cleanly into actions.  
- **Signal behaviour:** Aligning the shell’s interaction model with user expectations.  
- **Environment:** Creating environment variables structure and managing it.  

No external libraries beyond the standard C library were used except readline.

Strict memory management and leak prevention.

---

## ⚠️ System Requirements

This project must be run on a **Unix-like operating system**:

- **Linux**
- **macOS**
- **Windows via WSL2** (Windows Subsystem for Linux)


---
## 🔧 Running Minishell

**1.** Install dependencies:
#### On macOS
```
brew install readline
```

#### On Ubuntu
```
sudo apt-get update
sudo apt-get install build-essential libreadline-dev
```

**2.** Compile:
```
make
```

**3.** Run server with your configuration file:

```
./minishell
```

To clean:

```
make fclean
```
