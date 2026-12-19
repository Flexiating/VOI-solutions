# VOI 18 Bài 4 - Phần thưởng

Đề bài: [https://oj.vnoi.info/problem/voi18_bonus](https://oj.vnoi.info/problem/voi18_bonus) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Tổng giá trị trên hợp của p ≤ 5 hình vuông: dùng bao hàm – loại trừ trên 2^p − 1 tập con. Giao của các hình vuông (hình chữ nhật trục song song) vẫn là một hình chữ nhật, tổng của nó tính O(1) bằng mảng cộng dồn 2 chiều. Tập con lẻ cộng, tập con chẵn trừ. O(n² + k·2^p).

Sub 1: đánh dấu từng ô.

## Trạng thái

- Subtask có code: `sub1,sub4`
- Đã kiểm tra: mau+trau danh dau(500x2)
- Ghi chú: bao ham loai tru

## File

- `BONUS.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2018/Bai4_voi18_bonus 300
```
