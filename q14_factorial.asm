# Q14: Factorial (Recursive)
# int factorial(int n) {
#     if (n <= 1) return 1;
#     else return n * factorial(n - 1);
# }

.data
    prompt: .asciiz "Enter a number to calculate factorial: "
    result_msg: .asciiz "Factorial: "
    newline: .asciiz "\n"

.text
.globl main

main:
    # Print prompt
    li $v0, 4
    la $a0, prompt
    syscall

    # Read integer
    li $v0, 5
    syscall
    move $t0, $v0           # Save number in $t0

    # Call factorial function
    move $a0, $t0           # Argument
    jal factorial           # Call factorial function

    move $t1, $v0           # Save result

    # Print result message
    li $v0, 4
    la $a0, result_msg
    syscall

    # Print result
    li $v0, 1
    move $a0, $t1
    syscall

    # Print newline
    li $v0, 4
    la $a0, newline
    syscall

    # Exit program
    li $v0, 10
    syscall

# Factorial function (recursive)
factorial:
    # Argument: $a0 = n
    # Need to save $ra and $a0 on stack for recursion

    # Check base case: if (n <= 1)
    li $v0, 1                       # prepare return value = 1
    ble $a0, 1, factorial_return    # if n <= 1, return 1

    # Recursive case: save registers on stack
    addi $sp, $sp, -8               # allocate 8 bytes on stack
    sw $ra, 4($sp)                  # save return address
    sw $a0, 0($sp)                  # save n

    # Call factorial(n-1)
    addi $a0, $a0, -1               # $a0 = n - 1
    jal factorial                   # call factorial(n-1), result in $v0

    # Restore registers
    lw $a0, 0($sp)                  # restore n
    lw $ra, 4($sp)                  # restore return address
    addi $sp, $sp, 8                # deallocate stack space

    # Multiply n * factorial(n-1)
    mul $v0, $a0, $v0               # $v0 = n * factorial(n-1)

factorial_return:
    jr $ra                          # return
