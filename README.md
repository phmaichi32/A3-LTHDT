# Bài tập lớn A3 – Lập trình hướng đối tượng (INF211)

- **Trường:** ĐHSP Hà Nội 2 – Viện Công nghệ Thông tin
- **Nhóm:** 2
- **Chủ đề 18:** Ví điện tử và giao dịch (mô phỏng)
- **Kho GitHub:** https://github.com/phmaichi32/A3-LTHDT

## 1. Giới thiệu

Chương trình console C++17 mô phỏng hệ thống ví điện tử gồm 3 loại ví (`ViCaNhan`, `ViDoanhNghiep`, `ViDoanhNghiepLon`), các lệnh giao dịch có thể thực hiện và hoàn tác (`Nap`, `NapTuThe`, `Rut`, `Chuyen`), lịch sử dạng ngăn xếp (`LichSu`), quản lý người dùng (`NguoiDung`), mẫu thiết kế **Command** và **Factory** (`GiaoDichFactory`), cùng cơ chế:

- **Chuyển tiền nguyên tử:** thành công cả hai bên hoặc không bên nào (nếu lỗi giữa chừng sẽ tự khôi phục số dư và hạn mức ví nguồn).
- **Không dùng số thẻ thật:** nạp từ thẻ chỉ chấp nhận định dạng giả lập `TEST-XXXX` (4 chữ số cuối).
- **Đối chiếu tổng số dư:** so sánh tổng dự kiến (`Tổng nạp - Tổng rút`) với tổng số dư thực tế của tất cả ví để phát hiện sai lệch.

> **Mới bắt đầu đọc repo?** Hãy mở thư mục [`huongdan/`](huongdan/) và đọc theo thứ tự từ `01_TongQuanDuAn.md` đến `05_KiemThuVaLoiThuongGap.md`.

## 2. Cấu trúc thư mục

```text
A3-LTHDT/
├── .gitignore
├── README.md                  # Hướng dẫn biên dịch, chạy và cấu trúc dự án (Phụ lục A)
├── AI_LOG.md                  # Nhật ký sử dụng AI (Phụ lục B)
├── src/                       # Mã nguồn C++17 tách riêng .h và .cpp
│   ├── TienIch.h / .cpp       # Ngoại lệ LoiNghiepVu, định dạng tiền, kiểm tra dữ liệu nhập
│   ├── Vi.h / .cpp            # Vi (TT) -> ViCaNhan -> ViDoanhNghiep -> ViDoanhNghiepLon
│   ├── NguoiDung.h / .cpp     # Quản lý chủ ví và danh sách ví của từng người dùng
│   ├── GiaoDich.h / .cpp      # GiaoDich (TT) -> Nap -> NapTuThe; Rut; Chuyen
│   ├── GiaoDichFactory.h/.cpp # Mẫu thiết kế Factory tạo đối tượng giao dịch
│   ├── LichSu.h / .cpp        # Vector lưu lịch sử + Stack hoàn tác (LIFO)
│   ├── HeThongVi.h / .cpp     # Điều phối nghiệp vụ, đối chiếu tổng số dư
│   ├── Menu.h / .cpp          # Giao diện menu lặp và tách riêng từng hàm chức năng
│   └── main.cpp               # Điểm vào chương trình (ngắn gọn, chỉ gọi vòng lặp menu)
├── huongdan/                  # Tài liệu hướng dẫn đọc hiểu & tự làm dự án từ đầu
│   ├── 01_TongQuanDuAn.md
│   ├── 02_KienThucOOPCanBiet.md
│   ├── 03_LoTrinhTuLamTuDau.md
│   ├── 04_GiaiThichChiTietCode.md
│   └── 05_KiemThuVaLoiThuongGap.md
└── tailieu/                   # Đề bài, đề cương báo cáo và bản nháp chương 1, 2
```

## 3. Cây kế thừa và mẫu thiết kế

```text
Vi (trừu tượng)                     GiaoDich (trừu tượng)
 └── ViCaNhan (20 triệu/ngày)        ├── Nap
      └── ViDoanhNghiep (100 tr)     │    └── NapTuThe (mã TEST-XXXX)
           └── ViDoanhNghiepLon      ├── Rut
               (500 triệu/ngày)      └── Chuyen (nguyên tử + hoàn tác)
```

| Mẫu thiết kế | Lớp áp dụng | Vai trò |
|---|---|---|
| Command | `GiaoDich`, `Nap`, `NapTuThe`, `Rut`, `Chuyen`, `LichSu` | Đóng gói mỗi giao dịch thành một đối tượng lệnh để thực hiện và hoàn tác theo ngăn xếp LIFO |
| Factory | `GiaoDichFactory` | Tập trung việc tạo đối tượng giao dịch bằng `make_unique`, tránh rải rác `if-else` |

## 4. Cách biên dịch và chạy

### Cách 1: Dùng dòng lệnh `g++` (Windows / Linux / macOS)

Mở terminal tại thư mục gốc của dự án (`A3-LTHDT`):

```bash
g++ -std=c++17 -Wall -Wextra src/*.cpp -o vi_dien_tu
```

Sau đó chạy chương trình:

- **Windows (PowerShell / CMD):**
  ```powershell
  .\vi_dien_tu.exe
  ```
- **Linux / macOS:**
  ```bash
  ./vi_dien_tu
  ```

### Cách 2: Dùng Dev-C++ hoặc Code::Blocks

1. Tạo Project mới dạng **Console Application (C++)**.
2. Thêm toàn bộ các tệp `.h` và `.cpp` trong thư mục `src/` vào Project.
3. Bật chuẩn C++17 trong compiler options: thêm cờ **`-std=c++17`**.
   - *Dev-C++:* `Tools` → `Compiler Options` → tích *"Add the following commands when calling the compiler"* → nhập `-std=c++17`.
   - *Code::Blocks:* `Settings` → `Compiler...` → tab `Compiler Flags` → tích `C++17` (hoặc nhập `-std=c++17` trong `Other compiler options`).
4. Nhấn **Compile & Run (F11 / F9)**.

## 5. Các chức năng trên menu

| Mục | Chức năng | Ghi chú |
|---|---|---|
| 1 | Tạo ví mới | Chọn Ví cá nhân / Doanh nghiệp / Doanh nghiệp lớn |
| 2 | Nạp tiền | Nạp trực tiếp hoặc nạp từ thẻ giả lập (`TEST-XXXX`) |
| 3 | Rút tiền | Kiểm tra số dư và hạn mức ngày |
| 4 | Chuyển tiền | Trừ nguồn + cộng đích (nguyên tử: lỗi giữa chừng sẽ hoàn lại nguồn) |
| 5 | Hoàn tác giao dịch gần nhất | Lấy lệnh đỉnh ngăn xếp `LichSu` và gọi `hoanTac()` |
| 6 | Xem lịch sử giao dịch | Hiển thị tất cả giao dịch và trạng thái |
| 7 | Sao kê ví | Thông tin ví, hạn mức còn lại và các giao dịch liên quan |
| 8 | Đối chiếu tổng số dư | So sánh `Tổng dự kiến` và `Tổng thực tế` (cũng tự chạy sau mỗi giao dịch) |
| 9 | Xem danh sách người dùng & ví | Hiển thị quan hệ `NguoiDung` → các `Vi` |
| 10 | Chuyển sang ngày mới | Đặt lại hạn mức đã dùng để kiểm thử |
| 11 | Bật/Tắt giả lập lỗi chuyển tiền | Hỗ trợ kiểm thử hoàn tác tự động khi lỗi giữa chừng |
| 0 | Thoát | Kết thúc chương trình |

## 6. Phân công nhóm (theo đề bài)

| Thành viên | Phần phụ trách trong báo cáo |
|---|---|
| Trần Thị Ngọc Ánh | Chương 1. Giới thiệu bài toán |
| Đỗ Hoàng Việt | Chương 2. Phân tích và thiết kế |
| Phạm Mai Chi | Chương 3. Cài đặt; Chương 5. Làm việc nhóm, GitHub, AI; Chương 6. Kết luận |
| Hoàng Quỳnh Thư | Chương 4. Kiểm thử và kết quả |

> Lưu ý: Mã số sinh viên, số lượng commit và tỷ lệ % đóng góp sẽ được nhóm điền khớp với GitHub `Insights → Contributors` khi hoàn thiện báo cáo Word.
