#ifndef VI_H
#define VI_H

#include <iostream>
#include <string>

// Lop truu tuong dai dien cho mot vi dien tu bat ky trong he thong
class Vi {
protected:
    std::string maVi;
    std::string tenChu;
    long long soDu;
    long long daDungTrongNgay;  // Tong tien da rut + chuyen di trong ngay hom nay

public:
    Vi(const std::string& ma, const std::string& chu);
    virtual ~Vi() = default;

    // Cac phuong thuc ao thuan tuy: moi loai vi bat buoc phai tu quy dinh
    virtual long long hanMucNgay() const = 0;
    virtual long long soDuToiDa() const = 0;
    virtual std::string loaiVi() const = 0;

    // Phuong thuc ao co phien ban mac dinh, lop con co the ghi de
    virtual std::string moTaQuyenLoi() const;

    // Getter (co const de dam bao khong lam thay doi du lieu)
    const std::string& getMaVi() const;
    const std::string& getTenChu() const;
    long long getSoDu() const;
    long long getDaDungTrongNgay() const;
    long long getHanMucConLai() const;

    // Cac thao tac thay doi so du co kiem soat (tinh dong goi)
    void congTien(long long soTien);
    void truTienCoKiemTra(long long soTien);
    void hoanLaiTienDaTru(long long soTien);
    void truTienKhongHanMuc(long long soTien);
    void sangNgayMoi();

    // Nap chong toan tu so sanh 2 vi (cung ma vi la cung 1 vi)
    bool operator==(const Vi& khac) const;

    // Nap chong toan tu xuat de in nhanh thong tin tom tat cua vi
    friend std::ostream& operator<<(std::ostream& out, const Vi& vi);
};

// Muc 1: Vi ca nhan (ke thua tu Vi)
class ViCaNhan : public Vi {
public:
    ViCaNhan(const std::string& ma, const std::string& chu);

    long long hanMucNgay() const override;
    long long soDuToiDa() const override;
    std::string loaiVi() const override;
    std::string moTaQuyenLoi() const override;
};

// Muc 2: Vi doanh nghiep (ke thua tu ViCaNhan)
class ViDoanhNghiep : public ViCaNhan {
public:
    ViDoanhNghiep(const std::string& ma, const std::string& chu);

    long long hanMucNgay() const override;
    long long soDuToiDa() const override;
    std::string loaiVi() const override;
    std::string moTaQuyenLoi() const override;
};

// Muc 3: Vi doanh nghiep lon (ke thua tu ViDoanhNghiep)
class ViDoanhNghiepLon : public ViDoanhNghiep {
public:
    ViDoanhNghiepLon(const std::string& ma, const std::string& chu);

    long long hanMucNgay() const override;
    long long soDuToiDa() const override;
    std::string loaiVi() const override;
    std::string moTaQuyenLoi() const override;
};

#endif
