# HW/SW Final Project — SystemC Design & Co-Simulation

<p align="center">
  <img src="https://img.shields.io/badge/Language-SystemC-blue?style=for-the-badge" />
  <img src="https://img.shields.io/badge/Tool-Vivado%20HLS-orange?style=for-the-badge" />
  <img src="https://img.shields.io/badge/Board-Zybo%20Z7-green?style=for-the-badge" />
  <img src="https://img.shields.io/badge/Level-Behavioral%20%7C%20Structural-purple?style=for-the-badge" />
</p>

---

## 👥 Thông tin nhóm

| Họ và tên | MSSV | Vai trò |
|---|---|---|
| Nguyễn Minh Khang | 23119070 | Thành viên |
| Nguyễn Đức Phương | 23119097 | Thành viên |
| Nguyễn Thành Trung | 23119117 | Thành viên |

- **Lớp:** 23119CL1
- **GVHD:** Assoc. Prof. Phan Van Ca
- **Môn học:** HW/SW Co-Design

> ✅ Toàn bộ code trong repo này là sản phẩm gốc của nhóm.

---

## 📁 Cấu trúc thư mục

```
HW_SW_Final_Project/
│
├── README.md
│
├── Q1_FullSubtractor/              # Câu 1: Full Subtractor — Behavioral Level
│   ├── subtractor.h                #   Module header: khai báo SC_MODULE
│   ├── subtractor.cpp              #   Module source: logic phép trừ
│   └── tb_full_subtractor.cpp      #   Testbench + sc_main
│
├── Q2_ALU_4bit/                    # Câu 2: 4-bit ALU — Behavioral Level
│   ├── ALU.h                       #   Module header + opcode constants
│   ├── ALU.cpp                     #   ALU logic: ADD/SUB/INC/DEC/AND/OR/NAND/XOR
│   └── tb_alu.cpp                  #   Testbench + sc_main (4 test cases + VCD)
│
├── Q3_Mux_4bit/                    # Câu 3: 4-bit 4-to-1 MUX — Structural Level
│   ├── mux_1bit_4to1.h             #   Sub-module: 1-bit 4-to-1 MUX (header only)
│   ├── mux_4bit_4to1.h             #   Top-module header: kết nối 4 mux_1bit
│   ├── mux_4bit_4to1.cpp           #   Top-module source: wiring + split/combine
│   └── maintb.cpp                  #   Testbench + sc_main (8 test vectors + VCD)
│
├── Q4_FPGA_Deploy/                 # Câu 4: Deploy lên Zybo Z7 board
│   └── sub.xdc                     #   Vivado constraints: pin mapping SW/LED/BTN/CLK
│
├── B1a_GCD_SW/                     # B.1a: GCD Calculator — SW/SW Implementation
│   ├── Input.h                     #   InputModule: gửi test vector qua handshake
│   ├── gcd_calculator.h            #   GCDModule: Euclid algorithm (software)
│   └── tb.cpp                      #   sc_main: kết nối 2 module + VCD trace
│
├── B1b_GCD_HWSW/                   # B.1b: GCD Calculator — HW/SW Implementation
│   ├── input.h                     #   InputModule (SW): gửi dữ liệu tới Controller
│   ├── controller.h                #   Controller (SW): điều phối handshake + FSM
│   ├── gcd_hw.h                    #   GCD_HW (HW): Euclid theo từng clock cycle
│   └── tb_gcd_.cpp                 #   sc_main: kết nối 3 module + VCD trace
│
└── B2_Netbench_DigitMult/          # B.2: Netbench — NN_DigitMult Hardware Model
    ├── NN_DigitMult_Hardware.h     #   Hardware module header: FSM 4 states
    ├── sourcedigit.cpp             #   FSM implementation: WAIT/EXECUTE/OUTPUT/FINISH
    ├── Testbench.h                 #   Testbench module header
    ├── testdigit.cpp               #   Testbench source: 4 test cases với verify
    └── main.cpp                    #   sc_main + VCD trace
```

---

## 🔧 Công cụ & Môi trường

| Công cụ | Phiên bản | Mục đích |
|---|---|---|
| Vivado HLS | 2019.2+ | Tổng hợp & C Simulation |
| SystemC | 2.3.x | Ngôn ngữ mô tả phần cứng |
| GTKWave | 3.x | Xem file VCD waveform |
| Vivado Design Suite | 2019.2+ | Implementation & Bitstream (Q4) |

---

## 📚 Chi tiết từng phần

---

### Câu 1 — Full Subtractor (Behavioral Level)

**Yêu cầu:** Thiết kế mạch full subtractor bằng SystemC ở mức Behavioral.

#### 🔷 Nguyên lý

Mạch full subtractor thực hiện phép trừ 1-bit với 3 đầu vào và 2 đầu ra:

| Input | Ý nghĩa |
|---|---|
| `a_in` | Số bị trừ (minuend) |
| `b_in` | Số trừ (subtrahend) |
| `bin_in` | Bit mượn vào (borrow in) |

| Output | Công thức |
|---|---|
| `diff_out` | `A ⊕ B ⊕ Bin` |
| `bout_out` | `(~A & B) \| (Bin & ~(A ⊕ B))` |

#### 🔷 Bảng chân lý

| A | B | Bin | Diff | Bout |
|---|---|-----|------|------|
| 0 | 0 |  0  |  0   |  0   |
| 0 | 0 |  1  |  1   |  1   |
| 0 | 1 |  0  |  1   |  1   |
| 0 | 1 |  1  |  0   |  1   |
| 1 | 0 |  0  |  1   |  0   |
| 1 | 0 |  1  |  0   |  0   |
| 1 | 1 |  0  |  0   |  0   |
| 1 | 1 |  1  |  1   |  1   |

#### 🔷 Files

- `subtractor.h` — Khai báo `SC_MODULE(FullSubtractor)` với 3 input, 2 output
- `subtractor.cpp` — Implement `subtract_process()`, dùng `SC_METHOD` sensitive với 3 input
- `tb_full_subtractor.cpp` — Testbench duyệt tất cả 8 tổ hợp đầu vào, xuất file `full_subtractor_trace.vcd`

#### 🔷 Kết quả mô phỏng & Waveform

![Hình 1 : Simulation Log của Full Subtractor.](assets/hinh1.jpeg)
![Hình 2 : Waveform của Full Subtractor.](assets/hinh2.jpeg)
![Hình 3 : Minh chứng thực hiện](assets/hinh3.jpeg)

---

### Câu 2 — 4-bit ALU (Behavioral Level)

**Yêu cầu:** Thiết kế ALU 4-bit hỗ trợ 8 phép toán.

#### 🔷 Opcode table

| Opcode | Operation | Mô tả |
|--------|-----------|-------|
| `000` (0) | `ADD`  | `result = A + B`, `carry_out = carry` |
| `001` (1) | `SUB`  | `result = A - B`, `cb_out = borrow` |
| `010` (2) | `INC_A`| `result = A + 1`, `carry_out = carry` |
| `011` (3) | `DEC_A`| `result = A - 1`, `cb_out = borrow` |
| `100` (4) | `AND`  | `result = A & B` |
| `101` (5) | `OR`   | `result = A \| B` |
| `110` (6) | `NAND` | `result = ~(A & B)` |
| `111` (7) | `XOR`  | `result = A ^ B` |

#### 🔷 Interface

```cpp
sc_in<sc_uint<4>>  operand_a;      // Toán hạng A
sc_in<sc_uint<4>>  operand_b;      // Toán hạng B
sc_in<sc_uint<3>>  opcode;         // Mã lệnh 3-bit
sc_out<sc_uint<4>> result;         // Kết quả 4-bit
sc_out<sc_uint<1>> carry_borrow_out; // Carry (ADD/INC) hoặc Borrow (SUB/DEC)
```

#### 🔷 Test cases trong Testbench

| # | Op | A | B | Expected Result | C/B |
|---|----|----|---|-----------------|-----|
| 1 | ADD | 2 | 1 | 3 | 0 |
| 2 | SUB | 2 | 7 | 11 (0xB) | 1 (borrow) |
| 3 | AND | 0x3 | 0xA | 0x2 | 0 |
| 4 | XOR | 0x3 | 0xC | 0xF | 0 |

#### 🔷 Kết quả mô phỏng & Waveform

![Hình 4 : Simulation Log của ALU-4bit.](assets/hinh4.jpeg)
![Hình 5 : Waveform của ALU-4bit.](assets/hinh5.jpeg)
![Hình 6 : Minh chứng thực hiện](assets/hinh6.jpeg)

---

### Câu 3 — 4-bit 4-to-1 MUX (Structural Level)

**Yêu cầu:** Xây dựng bộ MUX 4-bit từ 4 module MUX 1-bit, theo **Structural Level**.

#### 🔷 Kiến trúc

```
         sel_in (2-bit)
              │
  ┌───────────┼───────────┐
  │           │           │
data_in0   data_in1   data_in2   data_in3
  │           │           │           │
  └─ mux_inst0 (bit0) ───────────────┘
  └─ mux_inst1 (bit1) ───────────────┘
  └─ mux_inst2 (bit2) ───────────────┘
  └─ mux_inst3 (bit3) ───────────────┘
                              │
                         data_out (4-bit)
```

Mỗi `mux_inst` xử lý 1 bit tương ứng của 4 bus đầu vào 4-bit. `sel_in` dùng chung cho cả 4 instance.

#### 🔷 Hai SC_METHOD trong `mux_4bit_4to1`:
- **`split_inputs_proc`**: Tách từng bit của `data_in[0..3]` ra các tín hiệu 1-bit nội bộ
- **`combine_outputs_proc`**: Ghép 4 bit đầu ra của 4 mux_inst thành `data_out` 4-bit

#### 🔷 Kết quả mô phỏng & Waveform

![Hình 7 : Simulation Log](assets/hinh7.jpeg)
![Hình 8 : Waveform](assets/hinh8.jpeg)
![Hình 9 : Minh chứng](assets/hinh9.jpeg)

---

### Câu 4 — Deploy lên Zybo Z7 Board

**Yêu cầu:** Nạp thiết kế Full Subtractor xuống FPGA Zybo Z7, dùng switch làm input và LED làm output.

#### 🔷 Pin Mapping (`sub.xdc`)

| Tín hiệu | Chân FPGA | Loại | Thiết bị |
|----------|-----------|------|----------|
| `ap_clk` | K17 | Clock | 125 MHz onboard |
| `a` | G15 | Input | Switch SW0 |
| `b` | P15 | Input | Switch SW1 |
| `bin` | W13 | Input | Switch SW2 |
| `ap_rst` | K18 | Input | Button BTN0 |
| `ap_start` | P16 | Input | Button BTN1 |
| `diff` | M14 | Output | LED LD0 |
| `bout` | M15 | Output | LED LD1 |
| `ap_done` | G14 | Output | LED LD2 |
| `ap_idle` | D18 | Output | LED LD3 |

#### 🔷 Quy trình deploy

```
1. Vivado HLS → C Synthesis → Export RTL (IP Catalog, Verilog)
2. Vivado → Add IP → Create Block Design → Make External
3. HDL Wrapper → Add constraints (sub.xdc) → Assign pins
4. Run Synthesis → Run Implementation → Generate Bitstream
5. Program Device → Test với switch & LED
```

#### 🔷 Minh chứng thực hiện trên Vivado & Zybo

![Hình 10 : Kết quả sau khi Synthesis.](assets/hinh10.jpeg)
![Hình 11 : Hộp thoại Configuration](assets/hinh11.jpeg)
![Hình 12: Kết quả sau khi add IP thành công](assets/hinh12.jpeg)
![Hình 13: Sơ đồ Block Design](assets/hinh13.jpeg)
![Hình 14 : HDL Wrapper](assets/hinh14.jpeg)
![Hình 15 : Tạo thành công file cấu hình bitstream để nạp vào board FPGA.](assets/hinh15.jpeg)

---

### B.1a — GCD Calculator: SW/SW Implementation

**Yêu cầu:** Hai module đồng thời tính GCD, giao tiếp bằng **standard handshake protocol**.

#### 🔷 Kiến trúc hệ thống

```
┌──────────────┐   a, b, valid   ┌──────────────┐
│  InputModule │ ──────────────► │  GCDModule   │
│    (SW)      │ ◄────────────── │    (SW)      │
└──────────────┘      ready      └──────────────┘
                                        │ gcd, done
                                        ▼
                                   [Output/Log]
```

#### 🔷 Handshake Protocol

```
InputModule:        ___valid___
                   |           |
ready:  ___________            ___________
```

1. GCDModule assert `ready = 1` khi sẵn sàng
2. InputModule gửi `a`, `b` và assert `valid = 1`
3. GCDModule latch dữ liệu, deassert `ready`
4. GCDModule tính toán (Euclid), assert `done = 1` khi xong

#### 🔷 Test vectors (Expected GCD)

| A | B | GCD |
|---|---|-----|
| 48 | 18 | **6** |
| 36 | 24 | **12** |
| 200 | 35 | **5** |
| 17 | 255 | **1** |
| 255 | 85 | **85** |

#### 🔷 Kết quả mô phỏng & Waveform

![Hình 16 : Simulation output và waveform](assets/hinh16.jpeg)

---

### B.1b — GCD Calculator: HW/SW Implementation

**Yêu cầu:** Mở rộng B.1a, phần tính GCD được đưa sang **phần cứng (HW)**, SW chỉ làm controller.

#### 🔷 Kiến trúc 3 module

```
┌──────────────┐  valid/ready  ┌──────────────┐  start/done  ┌──────────────┐
│  InputModule │ ◄────────────►│  Controller  │ ────────────►│   GCD_HW     │
│    (SW)      │               │    (SW)      │ ◄────────────│   (HW)       │
└──────────────┘               └──────────────┘  result/idle  └──────────────┘
```

#### 🔷 Vai trò từng module

| Module | Loại | Vai trò |
|--------|------|---------|
| `InputModule` | SW (SC_THREAD) | Cung cấp test vector (A, B) qua valid/ready |
| `Controller` | SW (SC_THREAD) | Nhận data → forward sang HW → đọc result |
| `GCD_HW` | HW (SC_THREAD) | Tính GCD bằng Euclid, 1 clock/bước trừ |

#### 🔷 Giao thức SW → HW (ap_ctrl_hs style)

| Signal | Hướng | Ý nghĩa |
|--------|-------|---------|
| `start` | SW → HW | Kích hoạt tính toán (1 cycle pulse) |
| `idle` | HW → SW | HW đang rảnh, sẵn sàng nhận lệnh |
| `done` | HW → SW | Kết quả đã sẵn sàng (1 cycle pulse) |
| `result` | HW → SW | GCD output 8-bit |

#### 🔷 Kết quả mô phỏng & Waveform

![Hình 17 : Simulation output và waveform (1)](assets/hinh17_1.jpeg)
![Hình 17 : Simulation output và waveform (2)](assets/hinh17_2.jpeg)

---

### B.2 — Netbench: NN_DigitMult Hardware Model

**Yêu cầu:** Thiết kế hardware model thay thế hàm `NN_DigitMult()` trong Netbench benchmark.

#### 🔷 Chức năng

Hàm `NN_DigitMult(a, b, c)` tính tích 64-bit của hai số 32-bit:
```
[a1 (high 32-bit)] [a0 (low 32-bit)] = b × c
```

#### 🔷 FSM 4 trạng thái

```
     ┌──────────────────────────────────────────────────────┐
     │                                                      │
     ▼                                                      │
  [WAIT] ──(enable=1)──► [EXECUTE] ──► [OUTPUT] ──► [FINISH]
     ▲                                                  │
     └──────────────────(enable=0)─────────────────────┘
```

| State | Hành động |
|-------|-----------|
| `WAIT` | `done=0`, chờ `enable=1` |
| `EXECUTE` | Tính `temp = b × c` (64-bit), lưu `resultLow` và `resultHigh` |
| `OUTPUT` | Ghi `a0 = resultLow`, `a1 = resultHigh`, assert `done=1` |
| `FINISH` | Chờ `enable=0`, deassert `done`, quay về `WAIT` |

#### 🔷 Interface

```cpp
sc_in<sc_uint<32>>  b, c;      // Hai toán hạng 32-bit đầu vào
sc_in<bool>         enable;    // Tín hiệu kích hoạt
sc_out<sc_uint<32>> a0;        // Kết quả 32-bit thấp (low)
sc_out<sc_uint<32>> a1;        // Kết quả 32-bit cao (high)
sc_out<bool>        done;      // Kết quả sẵn sàng
```

#### 🔷 Test cases

| b | c | Expected a1 (high) | Expected a0 (low) |
|---|---|---------------------|-------------------|
| `0xFFFFFFFF` | `0x00000002` | `0x00000001` | `0xFFFFFFFE` |
| `0x80000000` | `0x00000002` | `0x00000001` | `0x00000000` |
| `0x12345678` | `0x00001000` | `0x00000012` | `0x34567000` |
| `0x9ABCDEF0` | `0x00000010` | `0x00000009` | `0xABCDEF00` |

#### 🔷 Kết quả mô phỏng & Waveform

![Hình 18 : Simulation log của NN_DigitMult_HW (Log)](assets/hinh18_1.jpeg)
![Hình 18 : Simulation log của NN_DigitMult_HW (Details)](assets/hinh18.jpeg)
![Hình 19 : Waveform của NN_DigitMult_HW.](assets/hinh19.jpeg)
![Hình 20 : Minh chứng thực hiện](assets/hinh20.jpeg)

---

## 🚀 Hướng dẫn chạy với Vivado HLS

### Tạo Project mới

```
1. Mở Vivado HLS
2. File → New Project → Đặt tên project
3. Add Files: thêm file .h và .cpp tương ứng
4. Set Top Function: tên hàm top-level (ví dụ: sc_main)
5. Set Solution: chọn target device (Zybo Z7: xc7z010clg400-1)
```

### Chạy C Simulation

```
Project → Run C Simulation
→ Xem output trong Console
→ File .vcd được tạo trong thư mục solution
```

### Xem Waveform với GTKWave

Sau khi chạy mô phỏng thành công, các file `.vcd` (Value Change Dump) sẽ được tạo ra. Để quan sát dạng sóng:

```bash
# Sử dụng lệnh terminal để mở file .vcd tương ứng
gtkwave full_subtractor_trace.vcd
gtkwave alu_4bit_trace_4cases.vcd
gtkwave mux_trace.vcd
gtkwave gcd_waveform.vcd
gtkwave gcd_hw_sw_waveform.vcd
gtkwave NN_DigitMult_trace.vcd
```

---

## 🔍 Hướng dẫn cài đặt & sử dụng GTKWave trên Windows

GTKWave là phần mềm mã nguồn mở gọn nhẹ dùng để trực quan hóa và phân tích kết quả mô phỏng dạng sóng từ các file VCD được sinh ra bởi SystemC/Verilog/VHDL.

### 1. Hướng dẫn cài đặt

#### Cách 1: Tải trực tiếp bản Portable (Khuyên dùng)
1. Truy cập trang chủ GTKWave hoặc SourceForge để tải bản zip mới nhất dành cho Windows (ví dụ: `gtkwave-...-win64.zip`).
2. Giải nén vào một thư mục cố định (ví dụ: `C:\gtkwave`).
3. Thêm đường dẫn thư mục `bin` (ví dụ: `C:\gtkwave\bin`) vào biến môi trường **System PATH** của Windows để có thể gọi lệnh `gtkwave` từ bất kỳ cửa sổ CMD/PowerShell nào.

#### Cách 2: Cài đặt qua Package Manager (Scoop hoặc Chocolatey)
Nếu máy bạn có cài đặt Scoop hoặc Chocolatey, mở PowerShell chạy lệnh:
* **Scoop:** `scoop install gtkwave`
* **Chocolatey:** `choco install gtkwave`

---

### 2. Các bước xem dạng sóng (Waveform) chi tiết

Khi giao diện GTKWave mở lên với file VCD của bạn:

```
┌────────────────────────────────────────────────────────┐
│  GTKWave - [filename.vcd]                              │
├────────────────────────────────────────────────────────┤
│ 📁 File  🔍 Search  🛠️ Time  ⚙️ Window                   │
├───────────────┬────────────────────────────────────────┤
│ SST (Hierarchy)│ Waveform Viewer                        │
│ └─ tb (System)│                                        │
│               │ 0 ns    10 ns   20 ns   30 ns   40 ns  │
├───────────────┼────────────────────────────────────────┤
│ Signals       │                                        │
│ ├─ clk        │ █   █   █   █   █   █   █   █   █   █  │
│ ├─ A          │ ────[ 48 ]───────────[ 36 ]──────────  │
│ └─ B          │ ────[ 18 ]───────────[ 24 ]──────────  │
└───────────────┴────────────────────────────────────────┘
```

1. **Bước 1: Chọn Module mô phỏng**
   * Ở khung trên cùng bên trái (**SST** - System Search Tree), click chọn cấu trúc phân cấp module (ví dụ: `tb` hoặc `DUT_FullSubtractor_Instance`).
2. **Bước 2: Chọn tín hiệu cần quan sát**
   * Khung phía dưới bên trái (**Signals**) sẽ hiển thị danh sách các cổng/tín hiệu của module đó.
   * Chọn các tín hiệu bạn muốn xem (giữ `Ctrl` để chọn nhiều tín hiệu), sau đó click nút **Insert** ở góc dưới cùng bên trái hoặc nhấn phím `Enter` để kéo tín hiệu vào vùng hiển thị dạng sóng.
3. **Bước 3: Thu phóng và Phân tích thời gian**
   * Sử dụng các nút kính lúp trên thanh công cụ để zoom:
     * Zoom Fit: Thao tác nhanh để hiển thị toàn bộ khoảng thời gian mô phỏng.
     * Zoom In / Out (`Ctrl + Shift + +` / `Ctrl + Shift + -`): Phóng to/thu nhỏ để xem chi tiết từng cạnh clock.
   * Click chuột trái vào bất kỳ vị trí nào trên vùng dạng sóng để đặt **Marker** thời gian giúp đọc giá trị tức thời của tất cả tín hiệu tại điểm đó.
4. **Bước 4: Lưu cấu hình dạng sóng (.gtkw)**
   * Để không phải chọn lại tín hiệu ở những lần sau: Chọn **File** → **Write Save File** (hoặc nhấn `Ctrl + S`) để lưu lại cấu hình xem sóng dưới dạng file `.gtkw`.
   * Lần sau chỉ cần mở nhanh: `gtkwave full_subtractor_trace.vcd full_subtractor_trace.gtkw`.

---

> ⚠️ **Lưu ý:** Đặt đường dẫn project **không có dấu tiếng Việt** để tránh lỗi khi biên dịch trong Vivado HLS.

---

## 📝 Ghi chú kỹ thuật

- **SystemC Synthesizable Subset:** Tham chiếu tài liệu *"SystemC Synthesizable Subset Version 1.4.7"* bởi Accellera để đảm bảo code có thể tổng hợp được trong Vivado HLS.
- **SC_METHOD vs SC_THREAD:**
  - `SC_METHOD`: Dùng cho combinational logic (không có `wait()`)
  - `SC_THREAD`: Dùng cho sequential logic / handshake (có `wait()`)
- **Header-only design:** Để tương thích với Vivado HLS C Simulation, nhiều module được implement hoàn toàn trong file `.h`.
- **VCD Trace:** Tất cả testbench đều xuất file `.vcd` để kiểm tra waveform bằng GTKWave.

---

## 📊 Tóm tắt các khái niệm SystemC sử dụng

| Khái niệm | Ứng dụng trong project |
|-----------|------------------------|
| `SC_MODULE` | Định nghĩa tất cả các module |
| `sc_in / sc_out` | Port giao tiếp giữa module |
| `sc_signal` | Kết nối nội bộ trong testbench |
| `SC_METHOD` | ALU, Subtractor (combinational) |
| `SC_THREAD` | GCD, Controller, Testbenches (sequential) |
| `sensitive` | Danh sách tín hiệu kích hoạt SC_METHOD |
| `wait()` | Đồng bộ clock trong SC_THREAD |
| `sc_clock` | Tạo clock 10 ns cho GCD modules |
| `sc_trace / VCD` | Ghi waveform ra file .vcd |
| Handshake | valid/ready giữa InputModule và GCDModule |
| FSM | Controller (B.1b), NN_DigitMult_HW (B.2) |
| Structural Level | Q3: MUX 4-bit ghép từ 4 MUX 1-bit |

---

*Repo này là sản phẩm của nhóm sinh viên lớp 23119CL1, phục vụ môn học HW/SW Co-Design.*
