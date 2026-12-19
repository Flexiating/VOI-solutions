# VOI 17 Bài 5 - Xâu đối xứng

Đề bài: [https://oj.vnoi.info/problem/voi17_qpalin](https://oj.vnoi.info/problem/voi17_qpalin) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Một xâu là đối xứng cấp 0 khi và chỉ khi có tối đa một kí tự xuất hiện lẻ lần, nên chỉ cần mặt nạ chẵn/lẻ của số lần xuất hiện (|Ω| ≤ 5 → 32 mặt nạ).

Đếm f[r][mask][c] = số cách viết r kí tự còn lại sao cho cả xâu đối xứng cấp 0 và số vị trí tốt (tiền tố độ dài i, 1 < i < n, có mặt nạ ≤ 1 bit) đạt ít nhất k; c là số vị trí tốt đã có, cắt ở k. Số lượng tối đa 5^50 < 2^127 nên dùng __int128 (đọc t dạng xâu).

Dựng xâu thứ t: ở mỗi vị trí thử các kí tự theo thứ tự từ điển, nếu t ≤ số cách thì chọn, ngược lại trừ đi. O(n · 32 · k · |Ω|).

## Trạng thái

- Subtask có code: `sub5`
- Đã kiểm tra: mau+trau liet ke(500)
- Ghi chú: DP mat na + __int128

## File

- `QPALIN.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2017/Bai5_voi17_qpalin 300
```
