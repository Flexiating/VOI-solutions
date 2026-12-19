# VOI 11 Bài 3 - Hàng cây

Đề bài: [https://oj.vnoi.info/problem/treeline](https://oj.vnoi.info/problem/treeline) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Hàng cây hợp lệ là hoán vị không có 3 phần tử giảm dần (tránh mẫu 321).

Câu 1: đặt cây cao nhất ở vị trí p sinh ra bộ ba giảm khi và chỉ khi phía sau p có hai cây mà cây trước cao hơn cây sau. Vậy phần sau p phải tăng dần, và số cách = (độ dài hậu tố tăng dần dài nhất) + 1.

Câu 2: số hoán vị tránh 321 của N = n + 1 phần tử là số Catalan C(N) = (2N)! / (N!·(N+1)!). Vì 10^9 không phải số nguyên tố nên không chia được theo mod; thay vào đó phân tích ra thừa số nguyên tố, tính số mũ mỗi số nguyên tố bằng công thức Legendre, rồi nhân lại theo mod 10^9.

## Trạng thái

- Subtask có code: `sub2`
- Đã kiểm tra: mau+trau(400)
- Ghi chú: tranh 321: hau to tang + Catalan mod 1e9 qua thua so nguyen to

## File

- `TREELINE.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2011/Bai3_treeline 300
```
