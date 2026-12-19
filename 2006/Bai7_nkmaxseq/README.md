# VOI 06 Bài 7 - Dãy con dài nhất

Đề bài: [https://oj.vnoi.info/problem/nkmaxseq](https://oj.vnoi.info/problem/nkmaxseq) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Đặt S là tổng tiền tố. Cần max (j − i) với S[j] − S[i] ≥ p. Đặt mn[i] = min(S[0..i]) và mx[j] = max(S[j..n]); cả hai không tăng theo chỉ số. Hai con trỏ: nếu mx[j] − mn[i] ≥ p thì đoạn độ dài j − i khả thi, tăng j để thử dài hơn; ngược lại tăng i. O(n). Không có đoạn nào thỏa thì in −1.

## Trạng thái

- Subtask có code: `sub2`
- Đã kiểm tra: mau+trau(600)
- Ghi chú: min tien to / max hau to + hai con tro

## File

- `NKMAXSEQ.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2006/Bai7_nkmaxseq 300
```
