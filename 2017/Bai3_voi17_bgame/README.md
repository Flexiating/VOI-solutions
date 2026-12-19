# VOI 17 Bài 3 - Trò chơi

Đề bài: [https://oj.vnoi.info/problem/voi17_bgame](https://oj.vnoi.info/problem/voi17_bgame) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Một cạnh e thuộc một đường đi khép kín không lặp cạnh có mọi cạnh ≥ x khi và chỉ khi e nằm trên một chu trình của đồ thị gồm các cạnh trọng số ≥ x. Gọi best(e) là x lớn nhất như vậy; đáp án = max_e (w(e) + best(e)) (lấy e là cạnh lớn nhất của đường tối ưu).

Dựng rừng khung LỚN nhất (Kruskal giảm dần). Với cạnh ngoài cây f, đường đi trên cây giữa hai đầu của f gồm các cạnh ≥ w(f), nên chu trình đó có min = w(f) và max = cạnh lớn nhất trên đường. Vì vậy đáp án = max trên các cạnh ngoài cây f của w(f) + (cạnh lớn nhất trên đường đi cây giữa hai đầu f); không có cạnh ngoài cây thì in 0. Max trên đường đi tính bằng nhảy nhị phân (LCA). O(m log n).

Sub 2: BFS trên cây cho từng cạnh ngoài cây.

## Trạng thái

- Subtask có code: `sub2,sub3`
- Đã kiểm tra: mau+trau moi tap canh Euler(500x2)
- Ghi chú: rung khung lon nhat + LCA max

## File

- `BGAME.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2017/Bai3_voi17_bgame 300
```
