#include "Testbench.h"
#include <iostream>
#include <cstdint>
using namespace std;

void Testbench::stimulus() {
    sc_uint<DIGIT_WIDTH> test_b[] = { 0xFFFFFFFF, 0x80000000, 0x12345678, 0x9ABCDEF0 };
    sc_uint<DIGIT_WIDTH> test_c[] = { 0x00000002, 0x00000002, 0x00001000, 0x00000010 };
    bool                 test_enable[] = { true, true, true, true };

    for (int i = 0; i < 4; i++) {
        cout << "\n=======================" << endl;
        cout << "Test " << i + 1 << endl;

        b_sig.write(test_b[i]);
        c_sig.write(test_c[i]);
        enable_sig.write(test_enable[i]);

        wait(done_sig.posedge_event());

        enable_sig.write(false);

        sc_uint<DIGIT_WIDTH> a0 = a0_sig.read();
        sc_uint<DIGIT_WIDTH> a1 = a1_sig.read();
        uint64_t result   = ((uint64_t)a1 << 32) | (uint64_t)a0;
        uint64_t expected = (uint64_t)test_b[i].to_uint() * (uint64_t)test_c[i].to_uint();
        uint32_t expected_low  = (uint32_t)(expected & 0xFFFFFFFFULL);
        uint32_t expected_high = (uint32_t)(expected >> 32);

        cout << "Inputs: b = 0x" << hex << test_b[i] << ", c = 0x" << test_c[i] << dec << endl;
        cout << "Output: a1(high) = 0x" << hex << a1 << ", a0(low) = 0x" << a0 << dec << endl;
        cout << "Expected: high = 0x" << hex << expected_high << ", low = 0x" << expected_low << dec << endl;
        cout << "Full result: 0x" << hex << result << " (" << dec << result << ")" << endl;

        if ((a0.to_uint() == expected_low) && (a1.to_uint() == expected_high))
            cout << "Result: OK" << endl;
        else
            cout << "Result: FAIL" << endl;

        wait(5, SC_NS);
        while (done_sig.read()) { wait(1, SC_NS); }
    }

    sc_stop();
}

Testbench::Testbench(sc_module_name name) : sc_module(name) {
    hw_module = new NN_DigitMult_Hardware("hw_module");
    hw_module->b(b_sig);
    hw_module->c(c_sig);
    hw_module->enable(enable_sig);
    hw_module->a0(a0_sig);
    hw_module->a1(a1_sig);
    hw_module->done(done_sig);

    SC_THREAD(stimulus);
}

Testbench::~Testbench() {
    delete hw_module;
}
