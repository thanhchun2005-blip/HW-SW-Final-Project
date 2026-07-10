#include "mux_4bit_4to1.h"
#include <cstdio>

SC_MODULE(tb_mux_4bit_4to1) {
    sc_signal<sc_uint<4> > tb_data_in0;
    sc_signal<sc_uint<4> > tb_data_in1;
    sc_signal<sc_uint<4> > tb_data_in2;
    sc_signal<sc_uint<4> > tb_data_in3;
    sc_signal<sc_uint<2> > tb_sel_in;
    sc_signal<sc_uint<4> > tb_data_out;

    mux_4bit_4to1 *dut_inst;

    void stimulus_proc() {
        printf("-----------------------------------------------------\n");
        printf("Time SEL | IN0 IN1 IN2 IN3 | OUT\n");
        printf("-----------------------------------------------------\n");

        tb_data_in0.write(0xB); tb_data_in1.write(0xA); tb_data_in2.write(0x2); tb_data_in3.write(0x4); tb_sel_in.write(0); wait(10, SC_NS);
        tb_data_in0.write(0x2); tb_data_in1.write(0xA); tb_data_in2.write(0xB); tb_data_in3.write(0x5); tb_sel_in.write(1); wait(10, SC_NS);
        tb_data_in0.write(0x6); tb_data_in1.write(0x5); tb_data_in2.write(0xA); tb_data_in3.write(0xC); tb_sel_in.write(2); wait(10, SC_NS);
        tb_data_in0.write(0xB); tb_data_in1.write(0xA); tb_data_in2.write(0xC); tb_data_in3.write(0xD); tb_sel_in.write(3); wait(10, SC_NS);
        tb_data_in0.write(0xA); tb_data_in1.write(0xB); tb_data_in2.write(0xF); tb_data_in3.write(0xF); tb_sel_in.write(0); wait(10, SC_NS);
        tb_data_in0.write(0x2); tb_data_in1.write(0x3); tb_data_in2.write(0x5); tb_data_in3.write(0x6); tb_sel_in.write(1); wait(10, SC_NS);
        tb_data_in0.write(0xA); tb_data_in1.write(0xB); tb_data_in2.write(0x5); tb_data_in3.write(0x5); tb_sel_in.write(2); wait(10, SC_NS);
        tb_data_in2.write(0xE); wait(10, SC_NS);
        tb_data_in0.write(0x1); tb_data_in1.write(0x2); tb_data_in2.write(0x3); tb_data_in3.write(0x4); tb_sel_in.write(3); wait(10, SC_NS);

        printf("-----------------------------------------------------\n");
        sc_stop();
    }

    void monitor_proc() {
        printf("%-12s %d | %02X %02X %02X %02X | %02X\n",
            sc_time_stamp().to_string().c_str(),
            tb_sel_in.read().to_uint(),
            tb_data_in0.read().to_uint(),
            tb_data_in1.read().to_uint(),
            tb_data_in2.read().to_uint(),
            tb_data_in3.read().to_uint(),
            tb_data_out.read().to_uint());
    }

    SC_CTOR(tb_mux_4bit_4to1) {
        dut_inst = new mux_4bit_4to1("DUT_Mux_4bit_Instance");
        dut_inst->data_in0(tb_data_in0);
        dut_inst->data_in1(tb_data_in1);
        dut_inst->data_in2(tb_data_in2);
        dut_inst->data_in3(tb_data_in3);
        dut_inst->sel_in(tb_sel_in);
        dut_inst->data_out(tb_data_out);

        SC_THREAD(stimulus_proc);
        SC_METHOD(monitor_proc);
        sensitive << tb_data_out << tb_sel_in << tb_data_in0 << tb_data_in1 << tb_data_in2 << tb_data_in3;
        dont_initialize();
    }

    ~tb_mux_4bit_4to1() {
        delete dut_inst;
    }
};

int sc_main(int argc, char* argv[]) {
    sc_trace_file *wf = sc_create_vcd_trace_file("mux_trace");
    if (wf) {
        wf->set_time_unit(1, SC_NS);
    } else {
        printf("Cannot create VCD file\n");
    }

    tb_mux_4bit_4to1 testbench_inst("Testbench_Mux_4bit");

    if (wf) {
        sc_trace(wf, testbench_inst.tb_data_in0, "tb_data_in0");
        sc_trace(wf, testbench_inst.tb_data_in1, "tb_data_in1");
        sc_trace(wf, testbench_inst.tb_data_in2, "tb_data_in2");
        sc_trace(wf, testbench_inst.tb_data_in3, "tb_data_in3");
        sc_trace(wf, testbench_inst.tb_sel_in,   "tb_sel_in");
        sc_trace(wf, testbench_inst.tb_data_out, "tb_data_out");
    }

    printf("Bat dau mo phong\n");
    sc_start();
    printf("Ket thuc mo phong\n");

    if (wf) {
        sc_close_vcd_trace_file(wf);
        printf("VCD duoc tao\n");
    }

    return 0;
}
