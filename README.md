# Linux Kernel Pointer Formatting: Understanding `%p` vs `%pK`

## 1. Introduction

When printing kernel memory addresses, Linux provides different pointer format specifiers.

Two important ones are:

- `%p`
- `%pK`

Both are used to print kernel pointers, but they behave differently.

The main difference is that `%p` prints a hashed representation of the pointer, whereas `%pK` provides restricted pointer visibility based on the kernel security setting `kptr_restrict`.

Understanding these specifiers is important when developing Linux kernel modules, drivers, and debugging interfaces.

## 2. Why Is Pointer Protection Necessary?

Kernel memory addresses are sensitive information.

For example, consider the following kernel objects:

- `task_struct`
- Kernel stack
- `mm_struct`
- Kernel data structures

If an attacker discovers actual kernel memory addresses, this information can help weaken security protections such as KASLR (Kernel Address Space Layout Randomization).

KASLR randomizes the location of kernel code and data in memory.

Exposing kernel addresses through interfaces such as `/proc` and `/sys` can therefore create security risks.

Linux provides pointer formatting mechanisms to reduce unintended address exposure.

## 3. Understanding `%p`

`%p` is the standard kernel pointer format specifier.

Unlike userspace C `printf()`, where `%p` normally prints a raw hexadecimal address, Linux kernel `%p` prints a hashed representation by default.

Example:

```c
pr_info("task_struct : %p\n", current);
```

Possible output:

```text
task_struct : 00000000a1b2c3d4
```

Important points:

- Does not normally expose the actual kernel address.
- Prints a hashed pointer representation.
- Suitable for ordinary kernel pointer diagnostics.

## 4. Understanding `%pK`

`%pK` is a kernel-specific restricted pointer format specifier.

It is designed primarily for exposing pointer information through userspace-readable kernel interfaces such as:

- procfs (`/proc`)
- sysfs (`/sys`)

Its output is governed by the kernel security parameter:

```bash
/proc/sys/kernel/kptr_restrict
```

For example:

```c
pr_info("task_struct : %pK\n", current);
```

Depending on the applicable security restrictions, the actual pointer may be exposed or hidden.

When hidden, the output is typically:

```text
0000000000000000
```

The important distinction is that `%pK` allows the administrator to control pointer visibility through `kptr_restrict`.

**Note:** `%pK` is primarily intended for procfs/sysfs output. It should not be treated as a general replacement for `%p` in ordinary kernel logging.

## 5. Difference Between `%p` and `%pK`

| Feature | `%p` | `%pK` |
|---|---|---|
| Purpose | General pointer printing | Restricted pointer exposure |
| Output | Hashed representation | Controlled by `kptr_restrict` |
| Actual address | Normally hidden | May be visible depending on restrictions |
| Main usage | Kernel diagnostics | procfs/sysfs interfaces |
| Security control | Default pointer hashing | Runtime visibility control |

### Practical Rule for Kernel Development

| Requirement | Recommended Specifier |
|---|---|
| Normal pointer diagnostics | `%p` |
| Exposing a pointer through procfs | `%pK` |
| Exposing a pointer through sysfs | `%pK` |

## 6. Understanding `kptr_restrict`

The `kptr_restrict` parameter controls the visibility of pointers printed using `%pK`.

Inspect its current value:

```bash
cat /proc/sys/kernel/kptr_restrict
```

The parameter supports three values:

| Value | Behaviour |
|---|---|
| `0` | Does not apply the additional `%pK` restriction; pointer visibility follows the normal `%p` hashing behaviour. |
| `1` | Restricts visibility based on privilege and applicable access checks. |
| `2` | Hides kernel pointers regardless of privileges. |

### Temporarily Change the Setting

To set the restriction level to `1`:

```bash
sudo sysctl -w kernel.kptr_restrict=1
```

To check the updated value:

```bash
cat /proc/sys/kernel/kptr_restrict
```

**Important:** The setting controls `%pK` specifically. It does not turn ordinary `%p` into a raw pointer printer.

## 7. Visualizing Pointer Formatting

The following diagram illustrates the difference between the two format specifiers.

```text
                 Linux Kernel
                      |
               Pointer Printing
                      |
             +--------+--------+
             |                 |
            %p                %pK
             |                 |
       Hashed Pointer    Restricted Pointer
                               |
                        kptr_restrict
                               |
                   +-----------+-----------+
                   |           |           |
                   0           1           2
                   |           |           |
                Normal     Privilege    Always
                %p-style    checks      Hidden
                hashing
```

## 8. Conclusion

Pointer formatting is an important part of Linux kernel security.

The two format specifiers serve different purposes:

- `%p` prints a hashed representation of a kernel pointer and is suitable for normal kernel diagnostics.
- `%pK` provides controlled pointer visibility, primarily for procfs and sysfs interfaces.
- `kptr_restrict` allows the administrator to control whether `%pK` can expose actual kernel addresses.

Understanding their differences helps kernel developers build debugging interfaces without unnecessarily exposing sensitive kernel memory information.

**Remember:**

```c
/* Normal kernel pointer diagnostics */
pr_info("Pointer: %p\n", ptr);

/* Restricted pointer exposure */
seq_printf(m, "Pointer: %pK\n", ptr);
```
