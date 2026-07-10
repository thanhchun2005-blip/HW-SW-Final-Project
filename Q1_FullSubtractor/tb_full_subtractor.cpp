#include "systemc.h"
#include <iostream>
#include "subtractor.h"

SC_MODULE(FullSubtractor_TB) {
    sc_signal<sc_uint<1> > tb_a_in;
    sc_signal<sc_uint<1> > tb_b_in;
    sc_signal<sc_uint<1> > tb_bin_in;
    sc_signal<sc_uint<1> > tb_diff_out;
    sc_signal<sc_uint<1> > tb_bout_out;

    FullSubtractor *dut_fs;

    void stimulus_process();

    SC_CTOR(FullSubtractor_TB) {
        dut_fs = new FullSubtractor("DUT_FullSubtractor_Instance");
        dut_fs->a_in(tb_a_in);
        dut_fs->b_in(tb_b_in);
        dut_fs->bin_in(tb_bin_in);
        dut_fs->diff_out(tb_diff_out);
        dut_fs->bout_out(tb_bout_out);

        SC_THREAD(stimulus_process);
    }

    ~FullSubtractor_TB() {
        delete dut_fs;
    }
};

void FullSubtractor_TB::stimulus_process() {
    std::cout << "Time\tA\tB\tBin\t|\tDiff\tBout" << std::endl;
    std::cout << "----------------------------------------------------------" << std::endl;

    for (int a_val = 0; a_val <= 1; ++a_val) {
        for (int b_val = 0; b_val <= 1; ++b_val) {
            for (int bin_val_in = 0; bin_val_in <= 1; ++bin_val_in) {
                tb_a_in.write(static_cast<sc_uint<1> >(a_val));
                tb_b_in.write(static_cast<sc_uint<1> >(b_val));
                tb_bin_in.write(static_cast<sc_uint<1> >(bin_val_in));

                wait(1, SC_NS);

                std::cout << sc_time_stamp() << "\t"
                          << tb_a_in.read()  << "\t"
                          << tb_b_in.read()  << "\t"
                          << tb_bin_in.read()<< "\t|\t"
                          << tb_diff_out.read() << "\t"
                          << tb_bout_out.read() << std::endl;
            }
        }
    }

    sc_stop();
}

int sc_main(int argc, char* argv[]) {
    FullSubtractor_TB tb("Testbench_FullSubtractor_Instance");

    sc_trace_file *wf = sc_create_vcd_trace_file("full_subtractor_trace");
    wf->set_time_unit(1, SC_NS);

    sc_trace(wf, tb.tb_a_in,    "A_in");
    sc_trace(wf, tb.tb_b_in,    "B_in");
    sc_trace(wf, tb.tb_bin_in,  "Bin_in");
    sc_trace(wf, tb.tb_diff_out,"Diff_out");
    sc_trace(wf, tb.tb_bout_out,"Bout_out");

    std::cout << "Start Simulation" << std::endl;
    sc_start();
    std::cout << "End Simulation" << std::endl;

    if (wf) {
        sc_close_vcd_trace_file(wf);
        std::cout << "File VCD 'full_subtractor_trace.vcd'" << std::endl;
    }

    return 0;
}
