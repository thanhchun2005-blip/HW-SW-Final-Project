#include "NN_DigitMult_Hardware.h"
#include <iostream>

void NN_DigitMult_Hardware::fsm_process() {
    while (true) {
        switch (state) {
            case WAIT:
                std::cout << "[FSM] State: WAIT" << std::endl;
                done.write(false);
                if (enable.read()) {
                    std::cout << "[FSM] Enable received. Moving to EXECUTE" << std::endl;
                    state = EXECUTE;
                }
                break;

            case EXECUTE: {
                std::cout << "[FSM] State: EXECUTE" << std::endl;
                sc_uint<64> temp;
                temp = (sc_uint<64>)b.read() * (sc_uint<64>)c.read();
                resultLow  = (sc_uint<32>)temp.range(31,  0);
                resultHigh = (sc_uint<32>)temp.range(63, 32);
                state = OUTPUT;
                break;
            }

            case OUTPUT:
                std::cout << "[FSM] State: OUTPUT" << std::endl;
                a0.write(resultLow);
                a1.write(resultHigh);
                done.write(true);
                std::cout << "[FSM] Multiplication complete. Done asserted." << std::endl;
                state = FINISH;
                break;

            case FINISH:
                std::cout << "[FSM] State: FINISH" << std::endl;
                if (!enable.read()) {
                    done.write(false);
                    std::cout << "[FSM] Enable de-asserted. Returning to WAIT." << std::endl;
                    state = WAIT;
                }
                break;
        }

        wait(1, SC_NS);
    }
}

NN_DigitMult_Hardware::NN_DigitMult_Hardware(sc_module_name name)
    : sc_module(name), state(WAIT)
{
    SC_THREAD(fsm_process);
    done.initialize(false);
    a0.initialize(0);
    a1.initialize(0);
}
