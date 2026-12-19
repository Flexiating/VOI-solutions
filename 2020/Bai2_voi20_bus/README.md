# VOI 20 Bài 2 - Đi xe buýt

Đề bài: [https://oj.vnoi.info/problem/voi20_bus](https://oj.vnoi.info/problem/voi20_bus) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Sắp các tuyến A và B theo giá tăng dần. Nếu dùng i tuyến A rẻ nhất, gọi g(i) là số tuyến B rẻ nhất ít nhất cần thêm để s và t liên thông; số tiền = giá A thứ i + giá B thứ g(i). Đáp số là min theo i.

g(i) không tăng theo i, nên chia để trị: rec(il, ir, jl, jr) biết g(i) ∈ [jl, jr] với i ∈ [il, ir], DSU (có hoàn tác, không nén đường) đang chứa A[1..il] và B[1..jl]. Tính g(mid) bằng cách thêm dần B; nhánh trái có g ≥ g(mid), nhánh phải có g ≤ g(mid). Mỗi tầng thêm O(m) cạnh: O(m log² m).

Sub 2: thử mọi i, mỗi lần dựng DSU lại.

## Trạng thái

- Subtask có code: `sub2,sub4`
- Đã kiểm tra: mau+trau moi cap nguong(600x2)+lon
- Ghi chú: D&C + DSU hoan tac

## File

- `BUS.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2020/Bai2_voi20_bus 300
```
