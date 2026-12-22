#ifndef HE_THONG_VI_H
#define HE_THONG_VI_H

#include <memory>
#include <string>
#include <vector>

#include "LichSu.h"
#include "NguoiDung.h"
#include "Vi.h"

// Lop trung tam dieu phoi toan bo nghiep vu: nguoi dung, vi, lich su giao dich va doi chieu so du
class HeThongVi {
private:
    std::vector<std::unique_ptr<NguoiDung>> danhSachNguoiDung;
    std::vector<std::unique_ptr<Vi>> danhSachVi;
    LichSu lichSu;

    int demMaNguoiDung;
    int demMaVi;
    long long tongSoDuDuKien;
    bool cheDoGiaLapLoi;

    // Tim nguoi dung theo ten (khong phan biet hoa/thuong); neu chua co thi tao moi
    NguoiDung* timHoacTaoNguoiDung(const std::string& hoTen);

    // Ham dung chung de thuc thi moi loai giao dich (goi da hinh, luu lich su, doi chieu)
    void thucThiGiaoDich(std::unique_ptr<GiaoDich> gd);

public:
    HeThongVi();

    // Quan ly vi va nguoi dung
    Vi* taoVi(int loaiVi, const std::string& hoTenChuVi);
    int soLuongVi() const;
    Vi* layViTheoChiSo(int chiSo) const;
    void hienThiDanhSachVi() const;
    void hienThiDanhSachNguoiDung() const;

    // Cac nghiep vu giao dich chinh
    void napTien(int chiSoVi, long long soTien);
    void napTienTuThe(int chiSoVi, long long soTien, const std::string& maThe);
    void rutTien(int chiSoVi, long long soTien);
    void chuyenTien(int chiSoNguon, int chiSoDich, long long soTien);
    void hoanTacGanNhat();

    // Tra cuu va kiem soat
    void xemLichSu() const;
    void xemSaoKeVi(int chiSoVi) const;
    void doiChieuTongSoDu() const;

    // Tien ich ho tro kiem thu han muc va tinh toan ven
    void sangNgayMoi();
    void batTatGiaLapLoi();
    bool dangBatGiaLapLoi() const;
};

#endif
