# VOI 19 Bài 4 - Nén xâu

Đề bài: [https://oj.vnoi.info/problem/voi19_comstr](https://oj.vnoi.info/problem/voi19_comstr) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Mỗi kí tự của F_k là bản sao của một vị trí trong B = v + u = S[1..m1+m2]. Tạo mảng "nguồn" của m vị trí đầu bằng cách ghép mảng chỉ số theo luật Fibonacci (O(m log m)). F_k luôn bắt đầu bằng B, nên m1+m2 vị trí đầu luôn khớp.

Gom các vị trí i > m1+m2 theo nguồn j và đếm số lần mỗi chữ cái xuất hiện. Giữ B[j] thì lỗi = tổng_j − đếm_j[S[j]]; đổi B[j] sang chữ xuất hiện nhiều nhất thì giảm được đếm_j[tốt nhất] − đếm_j[S[j]]. Chọn tối đa r vị trí có mức giảm lớn nhất.

Sub 1 (r = 0): đếm trực tiếp.

## Trạng thái

- Subtask có code: `sub1,sub3`
- Đã kiểm tra: mau+trau moi cach doi(500x2)
- Ghi chú: gom theo nguon + tham lam

## File

- `COMSTR.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2019/Bai4_voi19_comstr 300
```
