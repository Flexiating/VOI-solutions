# VOI 05 Bài 4 - Khuôn thép

Đề bài: [https://oj.vnoi.info/problem/steel](https://oj.vnoi.info/problem/steel) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Nhận xét chính: vì đường thẳng của hai cạnh không kề nhau không cắt nhau trong tấm thép, nhát cắt theo cạnh e gồm chính cạnh e cộng hai phần kéo dài ở hai đầu. Phần kéo dài qua đỉnh v (chung với cạnh kề f) bằng 0 nếu f đã được cắt trước, ngược lại nó kéo tới biên tấm thép.

Vậy tại mỗi đỉnh v, cạnh nào trong hai cạnh qua v được cắt trước thì trả phần kéo dài của nó qua v (a_v hoặc b_v). Chi phí = chu vi khuôn + Σ min(a_v, b_v). Ngoại lệ: nếu mọi đỉnh đều chọn cùng một chiều quanh vòng thì không có thứ tự cắt nào thực hiện được, nên đổi lựa chọn ở một đỉnh có |a_v − b_v| nhỏ nhất. Mỗi phần kéo dài tính bằng giao tia với đa giác lồi: O(N·M).

## Trạng thái

- Subtask có code: `sub2`
- Đã kiểm tra: mau+trau moi thu tu cat(400)
- Ghi chú: moi dinh: canh cat truoc tra phan keo dai

## File

- `STEEL.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2005/Bai4_steel 300
```
