#include <systemc.h>
#include "Testbench.h"

int sc_main(int argc, char* argv[]) {
    Testbench tb("tb");

    sc_trace_file *wf = sc_create_vcd_trace_file("NN_DigitMult_trace");
    wf->set_time_unit(1, SC_NS);

    sc_trace(wf, tb.b_sig,      "b");
    sc_trace(wf, tb.c_sig,      "c");
    sc_trace(wf, tb.enable_sig, "enable");
    sc_trace(wf, tb.a0_sig,     "a0_low");
    sc_trace(wf, tb.a1_sig,     "a1_high");
    sc_trace(wf, tb.done_sig,   "done");

    sc_start();

    sc_close_vcd_trace_file(wf);

    return 0;
}
