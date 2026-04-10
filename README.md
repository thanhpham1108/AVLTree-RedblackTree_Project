# TASK 3 - HIỆN THỰC VECTORSTORE SỬ DỤNG CẤU TRÚC DỮ LIỆU CÂY


## 1. VectorRecord

* Thêm **thuộc tính `norm`** để lưu chuẩn Euclidean của vector, giúp tính toán nhanh cosine hoặc các metric khác.
* Constructor mới:

```c++
VectorRecord(int _id,
             const std::string &_rawText,
             std::vector<float> *_vec,
             double _dist,
             double _norm = 0);
```

* `_norm` mặc định = 0 nếu không tính trước.

---

## 2. Thêm vector mới (`addText`) nếu giá trị  node gần ref không phải root thì rebuild lại với độ phức tạp N vì mảng đã sort

---

## 3. Xóa vector (`remove`) nếu giá trị node gần ref không phải root thì rebuild lại với độ phức tạp N vì mảng đã sort

---

## 4. Cập nhật reference vector (`setReferenceVector`)

* Chọn node trung bình **theo khoảng cách từ reference vector** làm root. giống của thầy

---

## 5. Tìm K vector gần nhất (`topKNearest`)

1. **Tính chuẩn Euclidean** (norm) của query vector.
2. **Ước lượng bán kính D**: khoảng cách tối đa có thể chứa K nearest.
3. **Xác định vùng cần tìm**:

   * Gọi `lower_bound(nq - D)` và `upper_bound(nq + D)` trên cây AVL
   * Lấy ra khoảng key `[A; B]`
4. **Truy vấn các vector trong khoảng `[A; B]`** bằng `rangeQueryHelper`.
5. **Chọn ra K phần tử gần nhất** và **sort theo khoảng cách**.

---


## Tài liệu cấu trúc dữ liệu
---
| Tên cấu trúc dữ liệu   | File tài liệu                  |
|------------------------|--------------------------------|
| Coverage               | [Coverage.md](./document/Coverage.md)      
---

## Biên dịch

### **Lệnh biên dịch bình thường**
```bash
g++ -std=c++17 -o main -I. main.cpp tests/*.cpp src/*.cpp
```
- `-std=c++17` — Sử dụng tiêu chuẩn C++17.
- `-o main` — Tạo file thực thi `main`.
- `tests/*.cpp` — Tất cả file `.cpp` trong thư mục `tests`.
- `-I.` - Thêm thư mục hiện tại (.) vào include path (danh sách thư mục tìm header).

---

### **Lệnh biên dịch với AddressSanitizer (phát hiện lỗi bộ nhớ)**
```bash
g++ -std=c++17 -fsanitize=address -fno-omit-frame-pointer -g -O0 -Wall -Wextra -o main -I. main.cpp tests/*.cpp src/*.cpp
```
**Giải thích thêm:**
- `-fsanitize=address` — Bật AddressSanitizer để phát hiện lỗi như tràn bộ nhớ, use-after-free...
- `-fno-omit-frame-pointer` — Giữ thông tin stack trace để debug dễ hơn.
- `-g` — Thêm thông tin debug.
- `-O0` — Tắt tối ưu hóa để debug chính xác.
- `-Wall -Wextra` — Bật tất cả cảnh báo quan trọng.

## Quy tắc

> Không được include thêm thư viện ngoài những thư viện đã cho sẵn.

> Các hàm được thiết kế sẵn là các hàm cung cấp cho các bạn tiện sử dụng trong quá trình phát triển, các bạn có thể thêm/sửa/xóa các hàm này nếu muốn.

> Các hàm in ra đã được set up sẵn để phù hợp với các bài test, các bạn không được sửa đổi định dạng in ra của các hàm này.

---
<p align="center">
  <a href="https://www.facebook.com/Shiba.Vo.Tien">
    <img src="https://img.shields.io/badge/Facebook-1877F2?style=for-the-badge&logo=facebook&logoColor=white" alt="Facebook"/>
  </a>
  <a href="https://www.tiktok.com/@votien_shiba">
    <img src="https://img.shields.io/badge/TikTok-000000?style=for-the-badge&logo=tiktok&logoColor=white" alt="TikTok"/>
  </a>
  <a href="https://www.facebook.com/groups/khmt.ktmt.cse.bku?locale=vi_VN">
    <img src="https://img.shields.io/badge/Facebook%20Group-4267B2?style=for-the-badge&logo=facebook&logoColor=white" alt="Facebook Group"/>
  </a>
  <a href="https://www.facebook.com/CODE.MT.BK">
    <img src="https://img.shields.io/badge/Page%20CODE.MT.BK-0057FF?style=for-the-badge&logo=facebook&logoColor=white" alt="Facebook Page"/>
  </a>
  <a href="https://github.com/VoTienBKU">
    <img src="https://img.shields.io/badge/GitHub-181717?style=for-the-badge&logo=github&logoColor=white" alt="GitHub"/>
  </a>
</p>
