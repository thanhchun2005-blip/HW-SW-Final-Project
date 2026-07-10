#ifndef INPUT_MODULE_H
#define INPUT_MODULE_H

#include <systemc.h>
#include <iostream>

// input.h -- Module 1 (SW): Input Provider
// Role: Provides test vector pairs (A, B) to Controller via valid/ready handshake.
SC_MODULE(InputModule) {
    sc_out<sc_uint<8>> a;
    sc_out<sc_uint<8>> b;
    sc_out<bool>       valid;
    sc_in<bool>        ready;
    sc_in<bool>        clk;

    void input_process() {
        const int N = 5;
        sc_uint<8> a_vals[N] = { 48, 36, 200, 17, 255 };
        sc_uint<8> b_vals[N] = { 18, 24,  35,255,  85 };
        // Expected GCD: 6, 12, 5, 1, 85

        a.write(0); b.write(0); valid.write(false);
        wait();

        std::cout << "===========================================" << std::endl;
        std::cout << " GCD HW/SW -- InputModule: 5 test cases " << std::endl;
        std::cout << "===========================================" << std::endl;

        for (int i = 0; i < N; ++i) {
            while (!ready.read()) { wait(); }
            a.write(a_vals[i]); b.write(b_vals[i]); valid.write(true);
            std::cout << "[Input ] Sending A=" << a_vals[i] << " B=" << b_vals[i]
                      << " at " << sc_time_stamp() << std::endl;
            wait();
            valid.write(false);
            wait();
            while (!ready.read()) { wait(); }
        }

        std::cout << "===========================================" << std::endl;
        std::cout << "[Input ] All test cases done. Stopping." << std::endl;
        sc_stop();
    }

    SC_CTOR(InputModule) {
        SC_THREAD(input_process);
        sensitive << clk.pos();
    }
};

#endif // INPUT_MODULE_H
