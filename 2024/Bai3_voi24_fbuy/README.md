# VOI 24 Bài 3 - Thu mua nông sản

Đề bài: [https://oj.vnoi.info/problem/voi24_fbuy](https://oj.vnoi.info/problem/voi24_fbuy) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

W_k² bằng số cặp có thứ tự (x, y) trên đường đi cùng loại k (kể cả x = y). Đổi thứ tự tổng: tổng chi phí = Σ_x C[A_x]·through(x) + 2·Σ_{x<y cùng loại} C·f(x, y), trong đó through(x) là số xe đi qua x và f(x, y) = (số đỉnh phía x) · (số đỉnh phía y) khi cắt đường x–y = số xe đi qua cả hai. Khi làng t đổi loại a → b chỉ cần S(t, k) = Σ_{y loại k} f(t, y).

- Sub 1–4: tính S(t, k) bằng cách lấy t làm gốc, O(N) mỗi lần.

- Sub 5–7: gốc 1, chia ba trường hợp y là tổ tiên / con cháu / không liên quan của t. Mỗi loại (K ≤ 20) có BIT trên thứ tự Euler (tổng kích thước cây con, tổng trên đường lên gốc) cùng HLD để sửa các cạnh nhẹ; thêm mảng L[p][k] cho các con nhẹ. Mỗi lần đổi O(log N).

## Trạng thái

- Subtask có code: `sub1234,sub7`
- Đã kiểm tra: mau+trau(400x2)+lon 0.18s
- Ghi chú: BIT Euler + HLD theo loai

## File

- `FBUY.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2024/Bai3_voi24_fbuy 300
```
