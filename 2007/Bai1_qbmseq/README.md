# VOI 07 Bài 1 - Dãy con không giảm dài nhất

Đề bài: [https://oj.vnoi.info/problem/qbmseq](https://oj.vnoi.info/problem/qbmseq) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Dãy u_k = k(k+1)/2 là các số tam giác; x là số tam giác khi và chỉ khi 8x + 1 là số chính phương. Duyệt một lượt, giữ độ dài đoạn liên tiếp hiện tại gồm toàn số tam giác và không giảm; gặp số không phải tam giác thì đặt lại 0, gặp số nhỏ hơn số trước thì bắt đầu đoạn mới độ dài 1. O(n).

## Trạng thái

- Subtask có code: `sub1`
- Đã kiểm tra: mau+trau(500)
- Ghi chú: so tam giac: 8x+1 chinh phuong

## File

- `QBMSEQ.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2007/Bai1_qbmseq 300
```
