# Q12: Square of an integer
# int square(int x) { return x * x; }

.data
    prompt: .asciiz "Enter a number to square: "
    result_msg: .asciiz "Square: "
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

    # Call square function
    move $a0, $t0           # Argument
    jal square              # Call square function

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

# Square function
square:
    # Argument: $a0 = x
    # Return value goes in $v0
    mul $v0, $a0, $a0       # $v0 = x * x
    jr $ra                  # return to caller
