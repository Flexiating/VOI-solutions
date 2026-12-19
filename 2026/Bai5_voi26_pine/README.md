# VOI 26 Bài 5 - Cây thông

Đề bài: [https://oj.vnoi.info/problem/voi26_pine](https://oj.vnoi.info/problem/voi26_pine) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Khi w ≤ A thì A % w < A / 2, nên mỗi A_v chỉ thật sự đổi O(log A) lần. Độ đẹp: tổng (A_v % t) = tổng A_v − t · tổng ⌊A_v / t⌋, và tổng ⌊A_v / t⌋ = Σ_k #(A_v ≥ k·t). Giữ BIT đếm giá trị, mỗi truy vấn tốn O(maxA / t · log), tổng theo t là điều hòa.

- Sub 1: đi từng đỉnh trên đường đi.

- Sub 2–5: HLD + cây phân đoạn max; chỉ đi xuống nút có max ≥ w để cập nhật điểm.

## Trạng thái

- Subtask có code: `sub1,sub5`
- Đã kiểm tra: mau+trau(400x2)+lon 0.56s
- Ghi chú: HLD max + BIT

## File

- `PINE.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2026/Bai5_voi26_pine 300
```
