# VOI 25 Bài 2 - Lập trình Robot AI

Đề bài: [https://oj.vnoi.info/problem/voi25_roai](https://oj.vnoi.info/problem/voi25_roai) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Robot ở (u, 2) nhìn thấy (v, 0) khi đoạn thẳng cắt y = 1 tại x = (u + v)/2 nằm trong khe hở G (phần [0, N] không có tấm chắn); hai vách biên chặn mọi tia cắt y = 1 ngoài [0, N]. Vậy một robot thấy tập 2G − u, dài 2|G|. Hai robot cách nhau d thì phần chung dài |2G ∩ (2G + d)| = F(d). Đáp án = 4|G| − min F(d) với d = 1..N.

- Sub 1–3: thử mọi d, tính F(d) bằng hai con trỏ.

- Sub 4, 5: F là tổng các hàm hình thang của từng cặp khe, đổi độ dốc tại 4 điểm nguyên. Sắp xếp O(K²) sự kiện rồi quét để lấy min tại các điểm gãy trong [1, N].

## Trạng thái

- Subtask có code: `sub123,sub45`
- Đã kiểm tra: mau+trau hinh hoc(400x2)+lon 0.64s
- Ghi chú: quet su kien

## File

- `ROAI.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2025/Bai2_voi25_roai 300
```
