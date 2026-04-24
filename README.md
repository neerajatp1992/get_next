*This project has been created as part of the 42 curriculum by <your_login>.*

---

# 📌 get_next_line

## 📖 Description

The purpose of this project is to implement a function that reads a file descriptor line by line.

Each call to `get_next_line` returns the next line from a file, including the newline character (`\n`) if it exists.

The function must be able to:

* Handle continuous reading from a file
* Preserve unread data between function calls
* Work with different buffer sizes defined at compile time

The goal of this project is to understand:

* Static variables
* Dynamic memory allocation
* File descriptor handling
* Buffered reading

---

## ⚙️ Instructions

### 🛠 Compilation

Compile the project using:

```bash
cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c
```

Optional buffer size definition:

```bash
cc -D BUFFER_SIZE=42 ...
```

---

### ▶️ Execution Example

```c
int fd = open("file.txt", O_RDONLY);
char *line;

while ((line = get_next_line(fd)) != NULL)
{
    printf("%s", line);
    free(line);
}
close(fd);
```

---

## 🧠 Algorithm Explanation & Justification

### 🔹 Algorithm Used: Buffered Incremental Reading

This project uses a buffered reading approach with a static memory buffer.

### 🔁 How it works

1. Read data from file using `read()` into a temporary buffer
2. Append data to a static storage (`temp_mem`)
3. Continue until a newline (`\n`) or EOF is found
4. Extract one complete line
5. Store remaining data for the next call

### 📌 Why this approach is used

* Reduces number of system calls
* Efficient for large files
* Handles unknown file sizes
* Preserves state between function calls

### 📊 Complexity

* Time Complexity: O(n)
* Space Complexity: O(buffer + leftover data)

### ⚖️ Trade-offs

✔ Efficient and practical
✔ Works with dynamic file sizes
❌ Requires careful memory management
❌ Uses string joining which adds overhead

---

## 📚 Resources

### 📖 References

* Linux `read` system call manual
* POSIX file descriptor documentation
* 42 subject PDF for get_next_line

### 🤖 Use of AI

AI was used to:

* Clarify edge cases
* Improve understanding of static variables
* Structure documentation
* Review algorithm explanation

AI was used as a learning aid, not for direct blind code generation.

---

## 👨‍💻 Author

Created as part of the 42 School curriculum.
