# Q11: Sum of two integers
# int sum(int a, int b) { return a + b; }
# spim -file q11_sum.asm

.data
    prompt1: .asciiz "Enter last (a): "
    prompt2: .asciiz "Enter second number (b): "
    result_msg: .asciiz "Sum: "
    newline: .asciiz "\n"

.text
.globl main


main:
    # Print prompt for first number
    li $v0, 4
    la $a0, prompt1
    syscall

    # Read first integer
    li $v0, 5
    syscall
    move $t0, $v0           # Save first number in $t0

    # Print prompt for second number
    li $v0, 4
    la $a0, prompt2
    syscall

    # Read second integer
    li $v0, 5
    syscall
    move $t1, $v0           # Save second number in $t1

    # Call sum function
    move $a0, $t0           # First argument
    move $a1, $t1           # Second argument
    jal sum                 # Call sum function

    move $t2, $v0           # Save result

    # Print result message
    li $v0, 4
    la $a0, result_msg
    syscall

    # Print result
    li $v0, 1
    move $a0, $t2
    syscall

    # Print newline
    li $v0, 4
    la $a0, newline
    syscall

    # Exit program
    li $v0, 10
    syscall

# Sum function
sum:
    # Arguments: $a0 = a, $a1 = b
    # Return value goes in $v0
    add $v0, $a0, $a1  , $a2, $a3    # $v0 = a + b
    jr $ra                  # return to caller

; 4! = 4 * 3 * 2 * 1
; ($a0 <= 0)
loop:
    blez $a0, exit 
    mul $v0, $a0, $v0
    addi $a0, $a0, -1 
    ; (n= n-1)
    j loop
exit:
    jr $ra