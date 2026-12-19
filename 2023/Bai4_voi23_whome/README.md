# VOI 23 Bài 4 - Nhà gỗ

Đề bài: [https://oj.vnoi.info/problem/voi23_whome](https://oj.vnoi.info/problem/voi23_whome) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Sắp xếp các cột. Có phương án tối ưu mà mỗi ngôi nhà dùng một đoạn liên tiếp trong dãy đã sắp (đổi chỗ cột không làm chênh lệch tăng). Quy hoạch động dp[i][mask]: lợi nhuận lớn nhất khi đã xét i cột đầu, mask là tập mẫu đã xây ít nhất một nhà. Chuyển: bỏ cột i, hoặc kết thúc một nhà mẫu j bằng S_j cột cuối, lợi nhuận P − C·(a_i − a_{i−S_j+1})². O(N · 2^M · M).

Sub 1: thử mọi cách gán cột vào nhà.

## Trạng thái

- Subtask có code: `sub1,sub4`
- Đã kiểm tra: mau(2)+trau khong gia su lien tiep(400x2)+lon
- Ghi chú: DP bitmask

## File

- `WHOME.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2023/Bai4_voi23_whome 300
```
