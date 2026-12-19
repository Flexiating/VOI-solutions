# VOI 09 Bài 2 - Nút st - xung yếu

Đề bài: [https://oj.vnoi.info/problem/stnode](https://oj.vnoi.info/problem/stnode) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Nút xung yếu phải nằm trên mọi đường đi từ s tới t, nên trước hết tìm một đường bất kỳ P = p0 (= s), p1, …, pk (= t) bằng BFS.

Đi dọc P theo thứ tự: loang (DFS) từ p0, rồi từ p1, p2, …; khi loang không đi vào đỉnh thuộc P mà chỉ ghi lại chỉ số lớn nhất far của đỉnh P chạm tới. Tới bước i, nếu far = i thì mọi đường từ các đỉnh đã tới được đều phải qua p_i, tức p_i xung yếu. Sau đó loang tiếp từ p_i. Mỗi đỉnh, mỗi cạnh được xét một lần: O(n + m).

## Trạng thái

- Subtask có code: `sub2`
- Đã kiểm tra: mau+trau bo tung dinh(600)
- Ghi chú: duong s-t + loang theo far

## File

- `STNODE.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2009/Bai2_stnode 300
```
