#include <include/cpu.h>
#include <include/opcodes.h>
#include <stdio.h>

void update_flags(CPU *cpu, uint16_t result, uint16_t a, uint16_t b, OpCode op)
{
    cpu->flags = 0;
    if (result == 0)
        cpu->flags |= FLAG_ZERO;
    if (result & 0x8000)
        cpu->flags |= FLAG_NEGATIVE;
    if (op == OP_ADD)
    {
        if ((a ^ result) & (b ^ result) & 0x8000)
            cpu->flags |= FLAG_OVERFLOW;
    }
    else if (op == OP_SUB || op == OP_CMP)
    {
        if ((a ^ b) & (a ^ result) & 0x8000)
            cpu->flags |= FLAG_OVERFLOW;
    }
}

uint16_t alu_execute(CPU *cpu, OpCode op, uint16_t a, uint16_t b)
{
    uint16_t result = 0;
    switch (op)
    {
    case OP_ADD:
        result = a + b;
        break;
    case OP_SUB:
    case OP_CMP:
        result = a - b;
        break;
    case OP_AND:
        result = a & b;
        break;
    case OP_OR:
        result = a | b;
        break;
    case OP_XOR:
        result = a ^ b;
        break;
    case OP_NOT:
        result = ~a;
        break;
    case OP_SHL:
        result = a << (b & 0xF);
        break;
    case OP_SHR:
        result = a >> (b & 0xF);
        break;
    default:
        fprintf(stderr, "Calculator error: unknown operation 0x%X\n", op);
        return 0;
    }
    update_flags(cpu, result, a, b, op);
    return result;
}