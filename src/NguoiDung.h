#ifndef NGUOI_DUNG_H
#define NGUOI_DUNG_H

#include <string>
#include <vector>

#include "Vi.h"

// Lop quan ly thong tin mot nguoi dung va danh sach cac vi ma nguoi do so huu.
// Luu y: NguoiDung chi giu con tro tham chieu (Vi*), quyen so huu bo nho vi nam o HeThongVi.
class NguoiDung {
private:
    std::string maNguoiDung;
    std::string hoTen;
    std::vector<Vi*> danhSachVi;

public:
    NguoiDung(const std::string& ma, const std::string& ten);

    const std::string& getMaNguoiDung() const;
    const std::string& getHoTen() const;
    int soLuongVi() const;

    void themVi(Vi* vi);
    Vi* timVi(const std::string& maVi) const;
    long long tinhTongSoDu() const;
    void hienThiThongTin() const;
};

#endif
