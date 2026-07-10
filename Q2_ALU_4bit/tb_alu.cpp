// tb_alu_4bit.cpp
#include "systemc.h"
#include "ALU.h"
#include <iostream>
#include <iomanip>

SC_MODULE(ALU_4bit_TB) {
    sc_signal<sc_uint<4> > tb_operand_a;
    sc_signal<sc_uint<4> > tb_operand_b;
    sc_signal<sc_uint<3> > tb_opcode;
    sc_signal<sc_uint<4> > tb_result;
    sc_signal<sc_uint<1> > tb_carry_borrow_out;

    ALU_4bit *dut_alu;

    void stimulus_process();

    SC_CTOR(ALU_4bit_TB) {
        dut_alu = new ALU_4bit("DUT_ALU_Instance");
        dut_alu->operand_a(tb_operand_a);
        dut_alu->operand_b(tb_operand_b);
        dut_alu->opcode(tb_opcode);
        dut_alu->result(tb_result);
        dut_alu->carry_borrow_out(tb_carry_borrow_out);

        SC_THREAD(stimulus_process);
    }

    ~ALU_4bit_TB() {
        delete dut_alu;
    }
};

void ALU_4bit_TB::stimulus_process() {
    std::cout << std::endl;
    std::cout << "Time    | Opcode | A (hex) | B (hex) | Result (hex) | C/B_out | Description" << std::endl;
    std::cout << "------------------------------------------------------------------------------------" << std::endl;

    const char* op_names[] = {"ADD", "SUB", "INC_A", "DEC_A", "AND", "OR", "NAND", "XOR"};

    unsigned int current_op_idx;
    sc_uint<4> val_a, val_b;
    std::string desc;

    // Test 1: ADD 2 + 1
    current_op_idx = ALU_OP_ADD; val_a = 2; val_b = 1; desc = "2 + 1";
    tb_opcode.write(current_op_idx); tb_operand_a.write(val_a); tb_operand_b.write(val_b);
    wait(10, SC_PS);
    std::cout << std::setw(7) << sc_time_stamp() << " | " << std::setw(6) << current_op_idx << " | "
              << std::setw(7) << std::hex << tb_operand_a.read() << " | " << std::setw(7) << tb_operand_b.read() << " | "
              << std::setw(12) << tb_result.read() << " | " << std::setw(7) << tb_carry_borrow_out.read()
              << " | " << op_names[current_op_idx] << " (" << desc << ")" << std::dec << std::endl;
    std::cout << "------------------------------------------------------------------------------------" << std::endl;

    // Test 2: SUB 2 - 7 (borrow expected)
    current_op_idx = ALU_OP_SUB; val_a = 2; val_b = 7; desc = "2 - 7 (borrow expected)";
    tb_opcode.write(current_op_idx); tb_operand_a.write(val_a); tb_operand_b.write(val_b);
    wait(10, SC_PS);
    std::cout << std::setw(7) << sc_time_stamp() << " | " << std::setw(6) << current_op_idx << " | "
              << std::setw(7) << std::hex << tb_operand_a.read() << " | " << std::setw(7) << tb_operand_b.read() << " | "
              << std::setw(12) << tb_result.read() << " | " << std::setw(7) << tb_carry_borrow_out.read()
              << " | " << op_names[current_op_idx] << " (" << desc << ")" << std::dec << std::endl;
    std::cout << "------------------------------------------------------------------------------------" << std::endl;

    // Test 3: AND 0x3 AND 0xA
    current_op_idx = ALU_OP_AND; val_a = 0x3; val_b = 0xA; desc = "0x3 AND 0xA";
    tb_opcode.write(current_op_idx); tb_operand_a.write(val_a); tb_operand_b.write(val_b);
    wait(10, SC_PS);
    std::cout << std::setw(7) << sc_time_stamp() << " | " << std::setw(6) << current_op_idx << " | "
              << std::setw(7) << std::hex << tb_operand_a.read() << " | " << std::setw(7) << tb_operand_b.read() << " | "
              << std::setw(12) << tb_result.read() << " | " << std::setw(7) << tb_carry_borrow_out.read()
              << " | " << op_names[current_op_idx] << " (" << desc << ")" << std::dec << std::endl;
    std::cout << "------------------------------------------------------------------------------------" << std::endl;

    // Test 4: XOR 0x3 XOR 0xC
    current_op_idx = ALU_OP_XOR; val_a = 0x3; val_b = 0xC; desc = "0x3 XOR 0xC";
    tb_opcode.write(current_op_idx); tb_operand_a.write(val_a); tb_operand_b.write(val_b);
    wait(10, SC_PS);
    std::cout << std::setw(7) << sc_time_stamp() << " | " << std::setw(6) << current_op_idx << " | "
              << std::setw(7) << std::hex << tb_operand_a.read() << " | " << std::setw(7) << "---" << " | "
              << std::setw(12) << tb_result.read() << " | " << std::setw(7) << tb_carry_borrow_out.read()
              << " | " << op_names[current_op_idx] << " (" << desc << ")" << std::dec << std::endl;
    std::cout << "------------------------------------------------------------------------------------" << std::endl;

    sc_stop();
}

int sc_main(int argc, char* argv[]) {
    ALU_4bit_TB tb_instance("TB_ALU_Instance");

    sc_trace_file *wf = sc_create_vcd_trace_file("alu_4bit_trace_4cases");
    if (wf) {
        wf->set_time_unit(1, SC_PS);
        sc_trace(wf, tb_instance.tb_operand_a,       "Operand_A");
        sc_trace(wf, tb_instance.tb_operand_b,       "Operand_B");
        sc_trace(wf, tb_instance.tb_opcode,          "Opcode");
        sc_trace(wf, tb_instance.tb_result,          "Result_OUT");
        sc_trace(wf, tb_instance.tb_carry_borrow_out,"Carry_Borrow_OUT");
    } else {
        std::cerr << "Error: Could not create VCD file." << std::endl;
    }

    std::cout << "Starting ALU 4-bit simulation (4 cases) with VCD tracing..." << std::endl;
    sc_start();
    std::cout << "ALU 4-bit simulation (4 cases) finished." << std::endl;

    if (wf) {
        sc_close_vcd_trace_file(wf);
        std::cout << "VCD file 'alu_4bit_trace_4cases.vcd' has been created." << std::endl;
    }

    return 0;
}
