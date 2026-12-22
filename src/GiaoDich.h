#ifndef GIAO_DICH_H
#define GIAO_DICH_H

#include <iostream>
#include <string>

#include "Vi.h"

// Lop truu tuong dai dien cho mot lenh giao dich (ap dung Command Pattern).
// Luu y: GiaoDich chi giu con tro tham chieu (Vi*), khong tu xoa bo nho vi.
class GiaoDich {
protected:
    int maGiaoDich;
    Vi* viNguon;
    Vi* viDich;
    long long soTien;
    std::string thoiGian;
    bool daHoanTac;

public:
    GiaoDich(Vi* nguon, Vi* dich, long long tien);
    virtual ~GiaoDich() = default;

    // Cac phuong thuc ao thuan tuy: moi loai giao dich phai tu cai dat cach chay va hoan tac
    virtual void thucHien() = 0;
    virtual void hoanTac() = 0;
    virtual std::string tenLoai() const = 0;
    virtual std::string moTa() const = 0;

    // Muc thay doi tong so du toan he thong khi giao dich thanh cong:
    // Nap: +soTien | Rut: -soTien | Chuyen: 0
    virtual long long bienDongTongHeThong() const;

    void datMaGiaoDich(int ma);
    int getMaGiaoDich() const;
    long long getSoTien() const;
    const std::string& getThoiGian() const;
    bool laDaHoanTac() const;
    void danhDauDaHoanTac();

    // Kiem tra giao dich nay co lien quan den vi co maVi hay khong (dung cho sao ke)
    bool coLienQuanDenVi(const std::string& maVi) const;

    // Nap chong toan tu xuat de in nhanh mot giao dich
    friend std::ostream& operator<<(std::ostream& out, const GiaoDich& gd);
};

// Giao dich nap tien truc tiep vao vi
class Nap : public GiaoDich {
public:
    Nap(Vi* vi, long long tien);

    void thucHien() override;
    void hoanTac() override;
    std::string tenLoai() const override;
    std::string moTa() const override;
    long long bienDongTongHeThong() const override;
};

// Giao dich nap tien tu the gia lap (ke thua tu Nap - cay 3 muc: GiaoDich -> Nap -> NapTuThe)
class NapTuThe : public Nap {
private:
    std::string maTheGiaLap;

    // Chi chap nhan dung dinh dang gia lap TEST-XXXX (4 chu so), khong dung so the that
    bool kiemTraMaTheHopLe() const;

public:
    NapTuThe(Vi* vi, long long tien, const std::string& maThe);

    void thucHien() override;
    std::string tenLoai() const override;
    std::string moTa() const override;
};

// Giao dich rut tien tu vi
class Rut : public GiaoDich {
public:
    Rut(Vi* vi, long long tien);

    void thucHien() override;
    void hoanTac() override;
    std::string tenLoai() const override;
    std::string moTa() const override;
    long long bienDongTongHeThong() const override;
};

// Giao dich chuyen tien tu vi nguon sang vi dich (dam bao thanh cong ca hai hoac khong ben nao)
class Chuyen : public GiaoDich {
private:
    bool giaLapLoiGiuaChung;

public:
    Chuyen(Vi* nguon, Vi* dich, long long tien, bool giaLapLoi = false);

    void thucHien() override;
    void hoanTac() override;
    std::string tenLoai() const override;
    std::string moTa() const override;
};

#endif
