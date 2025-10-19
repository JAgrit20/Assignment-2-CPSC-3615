# MIPS Assembly Assignment Solutions

This directory contains MIPS assembly code for Questions 11-15 of Assignment 2.

## Files Created

1. **q11_sum.asm** - Sum of two integers
2. **q12_square.asm** - Square of an integer
3. **q13_max.asm** - Maximum of two integers
4. **q14_factorial.asm** - Factorial (recursive implementation)
5. **q15_abs.asm** - Absolute value

## How to Run the MIPS Programs

### Option 1: Using MARS MIPS Simulator (Recommended)

1. **Download MARS**:
   - Go to: http://courses.missouristate.edu/kenvollmar/mars/
   - Download MARS jar file (Mars4_5.jar or latest version)

2. **Run MARS**:
   ```bash
   java -jar Mars4_5.jar
   ```

3. **Load and Execute**:
   - File → Open → Select one of the .asm files
   - Press F3 or Tools → Assemble to assemble the code
   - Press F5 or Tools → Run to execute
   - Enter input values when prompted
   - View output in the "Run I/O" tab

### Option 2: Using SPIM Simulator

1. **Install SPIM**:
   ```bash
   sudo apt-get install spim
   ```

2. **Run a program**:
   ```bash
   spim -file q11_sum.asm
   ```

### Option 3: Using QtSpim (GUI version)

1. **Install QtSpim**:
   ```bash
   sudo apt-get install qtspim
   ```

2. **Run QtSpim**:
   - Open QtSpim
   - File → Load → Select .asm file
   - Click Run/Continue (F5)

## Testing Each Program

### Q11: Sum Function
```
Input: 5, 10
Expected Output: Sum: 15
```

### Q12: Square Function
```
Input: 7
Expected Output: Square: 49
```

### Q13: Max Function
```
Input: 15, 10
Expected Output: Maximum: 15
```

### Q14: Factorial Function
```
Input: 5
Expected Output: Factorial: 120

Input: 0
Expected Output: Factorial: 1
```

### Q15: Absolute Value Function
```
Input: -25
Expected Output: Absolute value: 25

Input: 42
Expected Output: Absolute value: 42
```

## Key MIPS Concepts Demonstrated

### Register Usage:
- **$a0-$a3**: Argument registers (function inputs)
- **$v0-$v1**: Return value registers (function outputs)
- **$ra**: Return address (where to return after function call)
- **$sp**: Stack pointer (for saving registers)
- **$t0-$t9**: Temporary registers

### Important Instructions:
- **jal label**: Jump and link (call function, save return address in $ra)
- **jr $ra**: Jump register (return from function)
- **add/sub/mul**: Arithmetic operations
- **bgt/blt/beq/bne**: Branch instructions (conditional jumps)
- **bgez/ble**: Branch if greater/equal to zero, branch if less/equal
- **lw/sw**: Load/store word (access memory/stack)

### Stack Operations (Q14 - Recursive):
```mips
addi $sp, $sp, -8    # Allocate 8 bytes on stack (grows down)
sw $ra, 4($sp)       # Save return address
sw $a0, 0($sp)       # Save argument

# ... function body ...

lw $a0, 0($sp)       # Restore argument
lw $ra, 4($sp)       # Restore return address
addi $sp, $sp, 8     # Deallocate stack space
```

## For Your Assignment Submission

You can copy just the **function part** of each file for your assignment answers:

### Q11 Answer (Function Only):
```mips
sum:
    add $v0, $a0, $a1
    jr $ra
```

### Q12 Answer (Function Only):
```mips
square:
    mul $v0, $a0, $a0
    jr $ra
```

### Q13 Answer (Function Only):
```mips
max:
    bgt $a0, $a1, return_a
    move $v0, $a1
    jr $ra
return_a:
    move $v0, $a0
    jr $ra
```

### Q14 Answer (Function Only):
```mips
factorial:
    li $v0, 1
    ble $a0, 1, factorial_return
    addi $sp, $sp, -8
    sw $ra, 4($sp)
    sw $a0, 0($sp)
    addi $a0, $a0, -1
    jal factorial
    lw $a0, 0($sp)
    lw $ra, 4($sp)
    addi $sp, $sp, 8
    mul $v0, $a0, $v0
factorial_return:
    jr $ra
```

### Q15 Answer (Function Only):
```mips
abs:
    bgez $a0, return_positive
    sub $v0, $zero, $a0
    jr $ra
return_positive:
    move $v0, $a0
    jr $ra
```

## Additional Resources

- MIPS Reference Card: https://inst.eecs.berkeley.edu/~cs61c/resources/MIPS_Green_Sheet.pdf
- MIPS Instruction Set: https://www.mips.com/products/architectures/mips32/
- MARS Documentation: http://courses.missouristate.edu/kenvollmar/mars/Help/MarsHelpIntro.html

Good luck with your assignment!
