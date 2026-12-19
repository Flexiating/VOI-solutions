# VOI 13 Bài 6 - Sản xuất đồ chơi

Đề bài: [https://oj.vnoi.info/problem/organ](https://oj.vnoi.info/problem/organ) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Số loại đàn từ một lô con k ống chỉ phụ thuộc k: f(k) = số hoán vị có không quá w vị trí giảm = tổng các số Euler A(k, d) với d ≤ w, trong đó A(k, d) = (d+1)·A(k−1, d) + (k−d)·A(k−1, d−1).

dp[j][i] = tổng lớn nhất khi chia i ống đầu thành j lô con hợp lệ (trọng lượng mỗi lô trong [bmin, bmax]); chuyển từ mọi vị trí cắt p hợp lệ. O(s·n²).

Các số rất lớn (tới cỡ 200!) nên cần số lớn (cơ số 10^9). Để nhanh, ước lượng bằng log10 rồi chỉ so sánh chính xác các ứng viên có log sát giá trị lớn nhất.

## Trạng thái

- Subtask có code: `sub3`
- Đã kiểm tra: mau+trau(500)+10 test n=200
- Ghi chú: so Euler + DP chia lo, so lon

## File

- `ORGAN.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2013/Bai6_organ 300
```
