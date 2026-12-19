# VOI 15 Bài 3 - Kế hoạch cải tổ

Đề bài: [https://oj.vnoi.info/problem/reform](https://oj.vnoi.info/problem/reform) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Gọi c là số thành phần liên thông (đếm cả đỉnh lẻ). Bỏ một cạnh rồi thêm một cạnh chỉ giảm số thành phần đi nhiều nhất 1.

• c ≥ 3: không có cách nào.

• c = 2: phải bỏ cạnh không phải cầu (bỏ cầu sẽ ra 3 thành phần), cạnh mới nối hai thành phần: (số cạnh không cầu) × s1 × s2.

• c = 1: bỏ cạnh không phải cầu thì đồ thị vẫn liên thông, thêm cạnh mới bất kỳ: (số cạnh không cầu) × (n(n−1)/2 − m). Bỏ cầu tách đồ thị thành a và n − a đỉnh: cạnh mới phải nối hai phần và khác chính cây cầu: a(n − a) − 1.

Tìm cầu và kích thước cây con bằng DFS (Tarjan, viết khử đệ quy). Kết quả tới ~1e15 nên dùng long long.

## Trạng thái

- Subtask có code: `sub3`
- Đã kiểm tra: mau+trau thu het(500)+lon
- Ghi chú: cau + dem theo so thanh phan

## File

- `REFORM.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2015/Bai3_reform 300
```
