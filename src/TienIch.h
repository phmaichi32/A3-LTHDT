#ifndef TIEN_ICH_H
#define TIEN_ICH_H

#include <stdexcept>
#include <string>

// Lop ngoai le dung rieng cho cac loi nghiep vu (vi du: khong du so du, vuot han muc...)
class LoiNghiepVu : public std::runtime_error {
private:
    std::string maLoi;

public:
    explicit LoiNghiepVu(const std::string& thongBao);
    LoiNghiepVu(const std::string& ma, const std::string& thongBao);

    const std::string& getMaLoi() const;
};

// Dinh dang so tien theo kieu Viet Nam: 1500000 -> "1.500.000 VND"
std::string dinhDangTien(long long soTien);

// Lay thoi gian hien tai dang chuoi: "dd/mm/yyyy HH:MM:SS"
std::string layThoiGianHienTai();

// Loai bo khoang trang thua o dau va cuoi chuoi
std::string catKhoangTrang(const std::string& chuoi);

// Doc 1 dong tu ban phim, tu xu ly neu luong nhap bi loi
std::string docDong();

// Doc 1 chuoi khong duoc de trong (vi du: ten chu vi, ma the)
std::string docChuoi(const std::string& loiMoi);

// Doc 1 so nguyen trong khoang [nhoNhat, lonNhat], sai se bat nhap lai
int docLuaChon(const std::string& loiMoi, int nhoNhat, int lonNhat);

// Doc so tien nguyen duong (> 0). Cho phep go lien (100000) hoac co dau cham (100.000)
long long docSoTien(const std::string& loiMoi);

#endif
