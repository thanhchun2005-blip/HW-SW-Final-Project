#ifndef INPUT_MODULE_H
#define INPUT_MODULE_H

#include <systemc.h>
#include <iostream>

// Module 1: InputModule (SW/SW GCD)
// Sends test vector pairs (A, B) to GCDModule via standard handshake.
SC_MODULE(InputModule) {
    // Output ports -> GCDModule
    sc_out<sc_uint<8>> a;     // Operand A (8-bit, 0-255)
    sc_out<sc_uint<8>> b;     // Operand B (8-bit, 0-255)
    sc_out<bool>       valid; // =1: data on a,b is valid

    // Input port <- GCDModule
    sc_in<bool> ready; // =1: GCDModule is ready for new input

    // Clock
    sc_in<bool> clk;

    void input_process() {
        // Test vectors (Expected GCD: 6, 12, 5, 1, 85)
        const int N = 5;
        sc_uint<8> a_vals[N] = { 48, 36, 200, 17, 255 };
        sc_uint<8> b_vals[N] = { 18, 24,  35,255,  85 };

        a.write(0); b.write(0); valid.write(false);
        wait(); // 1 cycle stabilize

        std::cout << "===========================================" << std::endl;
        std::cout << " GCD Calculator - SW/SW Implementation "    << std::endl;
        std::cout << " InputModule: 5 test cases"                  << std::endl;
        std::cout << "===========================================" << std::endl;

        for (int i = 0; i < N; ++i) {
            // Step 1: Wait until GCDModule is ready
            while (!ready.read()) { wait(); }

            // Step 2: Put data and assert valid
            a.write(a_vals[i]); b.write(b_vals[i]); valid.write(true);
            std::cout << "[Input] Sending A=" << a_vals[i] << " B=" << b_vals[i]
                      << " Time=" << sc_time_stamp() << std::endl;
            wait(); // Hold valid for 1 clock cycle

            // Step 3: Deassert valid
            valid.write(false);
            wait();
            while (!ready.read()) { wait(); }
        }

        std::cout << "===========================================" << std::endl;
        std::cout << "[Input] All test cases sent. Stopping."     << std::endl;
        sc_stop();
    }

    SC_CTOR(InputModule) {
        SC_THREAD(input_process);
        sensitive << clk.pos();
    }
};

#endif // INPUT_MODULE_H
