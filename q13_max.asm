# Q13: Maximum of two integers
# int max(int a, int b) { return (a > b) ? a : b; }

.data
    prompt1: .asciiz "Enter first number (a): "
    prompt2: .asciiz "Enter second number (b): "
    result_msg: .asciiz "Maximum: "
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

    # Call max function
    move $a0, $t0           # First argument
    move $a1, $t1           # Second argument
    jal max                 # Call max function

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

# Max function
max:
    # Arguments: $a0 = a, $a1 = b
    # Return value goes in $v0

    bgt $a0, $a1, return_a   # if a > b, return a
    move $v0, $a1            # else return b
    jr $ra

return_a:
    move $v0, $a0            # return a
    jr $ra
