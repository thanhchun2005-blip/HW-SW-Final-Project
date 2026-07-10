#ifndef ALU_4BIT_H
#define ALU_4BIT_H

#include "systemc.h"

const unsigned int ALU_OP_ADD   = 0; // A + B
const unsigned int ALU_OP_SUB   = 1; // A - B
const unsigned int ALU_OP_INC_A = 2; // A + 1
const unsigned int ALU_OP_DEC_A = 3; // A - 1
const unsigned int ALU_OP_AND   = 4; // A & B
const unsigned int ALU_OP_OR    = 5; // A | B
const unsigned int ALU_OP_NAND  = 6; // ~(A & B)
const unsigned int ALU_OP_XOR   = 7; // A ^ B

SC_MODULE(ALU_4bit) {
    // Input Ports
    sc_in<sc_uint<4> > operand_a; // 4-bit Operand A
    sc_in<sc_uint<4> > operand_b; // 4-bit Operand B
    sc_in<sc_uint<3> > opcode;    // 3-bit Opcode for function selection

    // Output Ports
    sc_out<sc_uint<4> > result;           // 4-bit Result
    sc_out<sc_uint<1> > carry_borrow_out; // carry(ADD/INC) / borrow(SUB/DEC)

    void process_alu_operations();

    SC_CTOR(ALU_4bit) {
        SC_METHOD(process_alu_operations);
        sensitive << operand_a << operand_b << opcode;
    }
};

#endif // ALU_4BIT_H
