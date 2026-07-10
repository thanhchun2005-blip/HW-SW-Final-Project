#include "ALU.h"
#include <iostream>
#include <iomanip>

void ALU_4bit::process_alu_operations() {
    sc_uint<4> a   = operand_a.read();
    sc_uint<4> b   = operand_b.read();
    sc_uint<3> op  = opcode.read();

    sc_uint<5> wide_result = 0; // 5-bit for carry/borrow detection
    sc_uint<4> res         = 0;
    sc_uint<1> cb          = 0;

    switch (op) {
        case ALU_OP_ADD:
            wide_result = a + b;
            res = wide_result.range(3, 0);
            cb  = wide_result[4];
            break;
        case ALU_OP_SUB:
            cb  = (a < b) ? 1 : 0; // borrow
            res = a - b;
            break;
        case ALU_OP_INC_A:
            wide_result = a + 1;
            res = wide_result.range(3, 0);
            cb  = wide_result[4];
            break;
        case ALU_OP_DEC_A:
            cb  = (a == 0) ? 1 : 0;
            res = a - 1;
            break;
        case ALU_OP_AND:
            res = a & b;
            cb  = 0;
            break;
        case ALU_OP_OR:
            res = a | b;
            cb  = 0;
            break;
        case ALU_OP_NAND:
            res = ~(a & b);
            cb  = 0;
            break;
        case ALU_OP_XOR:
            res = a ^ b;
            cb  = 0;
            break;
        default:
            res = 0;
            cb  = 0;
            break;
    }

    result.write(res);
    carry_borrow_out.write(cb);
}
