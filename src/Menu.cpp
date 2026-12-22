#include "Menu.h"

#include <iostream>

#include "TienIch.h"

using namespace std;

void hienThiMenu(bool dangBatGiaLapLoi) {
    cout << "\n============================================\n";
    cout << "   HE THONG VI DIEN TU & GIAO DICH (MO PHONG)\n";
    cout << "============================================\n";
    cout << "  1. Tao vi moi\n";
    cout << "  2. Nap tien\n";
    cout << "  3. Rut tien\n";
    cout << "  4. Chuyen tien\n";
    cout << "  5. Hoan tac giao dich gan nhat\n";
    cout << "  6. Xem lich su giao dich\n";
    cout << "  7. Sao ke vi\n";
    cout << "---------- Tien ich doi chieu / test ----------\n";
    cout << "  8. Doi chieu tong so du\n";
    cout << "  9. Xem danh sach nguoi dung & vi\n";
    cout << " 10. Chuyen sang ngay moi (lam moi han muc)\n";
    cout << " 11. Bat/Tat gia lap loi chuyen tien (hien tai: "
         << (dangBatGiaLapLoi ? "BAT" : "TAT") << ")\n";
    cout << "  0. Thoat\n";
    cout << "============================================\n";
}

int chonViTuDanhSach(const HeThongVi& heThong, const string& loiMoi) {
    if (heThong.soLuongVi() == 0) {
        throw LoiNghiepVu("CHUA_CO_VI", "He thong chua co vi nao. Hay chon muc 1 de tao vi truoc!");
    }

    heThong.hienThiDanhSachVi();
    int stt = docLuaChon(loiMoi, 1, heThong.soLuongVi());
    return stt - 1;  // Chuyen tu so thu tu (1..n) sang chi so mang (0..n-1)
}

void xuLyTaoVi(HeThongVi& heThong) {
    cout << "\n--- TAO VI MOI ---\n";
    cout << "1. Vi ca nhan (han muc 20.000.000 VND/ngay)\n";
    cout << "2. Vi doanh nghiep (han muc 100.000.000 VND/ngay)\n";
    cout << "3. Vi doanh nghiep lon (han muc 500.000.000 VND/ngay)\n";

    int loai = docLuaChon("Chon loai vi (1-3): ", 1, 3);
    string hoTen = docChuoi("Nhap ten chu vi: ");
    heThong.taoVi(loai, hoTen);
}

void xuLyNapTien(HeThongVi& heThong) {
    cout << "\n--- NAP TIEN ---\n";
    int chiSo = chonViTuDanhSach(heThong, "Chon so thu tu vi can nap: ");

    cout << "1. Nap tien truc tiep\n";
    cout << "2. Nap tien tu the gia lap (ma dang TEST-1234)\n";
    int hinhThuc = docLuaChon("Chon hinh thuc (1-2): ", 1, 2);

    long long soTien = docSoTien("Nhap so tien can nap (VND): ");

    if (hinhThuc == 1) {
        heThong.napTien(chiSo, soTien);
    } else {
        string maThe = docChuoi("Nhap ma the gia lap (TEST-XXXX): ");
        heThong.napTienTuThe(chiSo, soTien, maThe);
    }
}

void xuLyRutTien(HeThongVi& heThong) {
    cout << "\n--- RUT TIEN ---\n";
    int chiSo = chonViTuDanhSach(heThong, "Chon so thu tu vi can rut: ");
    long long soTien = docSoTien("Nhap so tien can rut (VND): ");
    heThong.rutTien(chiSo, soTien);
}

void xuLyChuyenTien(HeThongVi& heThong) {
    cout << "\n--- CHUYEN TIEN ---\n";
    if (heThong.soLuongVi() < 2) {
        throw LoiNghiepVu("THIEU_VI", "Can it nhat 2 vi de thuc hien chuyen tien!");
    }

    int nguon = chonViTuDanhSach(heThong, "Chon so thu tu vi NGUON: ");
    int dich = chonViTuDanhSach(heThong, "Chon so thu tu vi DICH: ");
    if (nguon == dich) {
        throw LoiNghiepVu("TRUNG_VI", "Khong the chuyen tien cho chinh minh!");
    }

    long long soTien = docSoTien("Nhap so tien can chuyen (VND): ");
    heThong.chuyenTien(nguon, dich, soTien);
}

void xuLyHoanTac(HeThongVi& heThong) {
    cout << "\n--- HOAN TAC GIAO DICH GAN NHAT ---\n";
    heThong.hoanTacGanNhat();
}

void xuLyXemLichSu(const HeThongVi& heThong) {
    heThong.xemLichSu();
}

void xuLySaoKe(const HeThongVi& heThong) {
    cout << "\n--- SAO KE VI ---\n";
    int chiSo = chonViTuDanhSach(heThong, "Chon so thu tu vi can sao ke: ");
    heThong.xemSaoKeVi(chiSo);
}

void xuLyDoiChieu(const HeThongVi& heThong) {
    heThong.doiChieuTongSoDu();
}

void xuLyXemDanhSach(const HeThongVi& heThong) {
    heThong.hienThiDanhSachNguoiDung();
}

void xuLySangNgayMoi(HeThongVi& heThong) {
    heThong.sangNgayMoi();
}

void xuLyBatTatGiaLapLoi(HeThongVi& heThong) {
    heThong.batTatGiaLapLoi();
}

void chayChuongTrinh(HeThongVi& heThong) {
    int luaChon = 0;

    do {
        hienThiMenu(heThong.dangBatGiaLapLoi());
        luaChon = docLuaChon("Nhap lua chon (0-11): ", 0, 11);

        try {
            switch (luaChon) {
                case 1: xuLyTaoVi(heThong); break;
                case 2: xuLyNapTien(heThong); break;
                case 3: xuLyRutTien(heThong); break;
                case 4: xuLyChuyenTien(heThong); break;
                case 5: xuLyHoanTac(heThong); break;
                case 6: xuLyXemLichSu(heThong); break;
                case 7: xuLySaoKe(heThong); break;
                case 8: xuLyDoiChieu(heThong); break;
                case 9: xuLyXemDanhSach(heThong); break;
                case 10: xuLySangNgayMoi(heThong); break;
                case 11: xuLyBatTatGiaLapLoi(heThong); break;
                case 0: cout << "\nTam biet! Cam on ban da su dung chuong trinh.\n"; break;
            }
        } catch (const LoiNghiepVu& e) {
            cout << "\n[THAT BAI - " << e.getMaLoi() << "] " << e.what() << "\n";
        } catch (const exception& e) {
            cout << "\n[LOI HE THONG] " << e.what() << "\n";
        }
    } while (luaChon != 0);
}
