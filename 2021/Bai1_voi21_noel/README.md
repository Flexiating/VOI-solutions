# VOI 21 Bài 1 - Tặng quà

Đề bài: [https://oj.vnoi.info/problem/voi21_noel](https://oj.vnoi.info/problem/voi21_noel) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Cố định điểm cắt p (i_m ≤ p < i_{m+1}). Khi đó cần dãy con chung dài nhất giữa c[1..p] và c[p+1..2n], trong đó hai phần tử "khớp" khi |a − b| ≤ d. Vì c là hoán vị, mỗi giá trị chỉ khớp với ≤ 2d + 1 ≤ 11 vị trí, nên dùng LCS thưa: duyệt phần đầu theo thứ tự, với mỗi vị trí khớp ở phần sau (xét giảm dần) cập nhật mảng kiểu dãy tăng dài nhất bằng chặt nhị phân. Tổng O(n² · d · log n).

Sub 1–2: LCS O(n²) cho mỗi điểm cắt.

## Trạng thái

- Subtask có code: `sub2,sub3`
- Đã kiểm tra: mau+trau(400x2)+lon 0.31s
- Ghi chú: LCS thua

## File

- `NOEL.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2021/Bai1_voi21_noel 300
```
