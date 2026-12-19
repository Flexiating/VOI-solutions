# VOI 06 Bài 1 - Chọn ô

Đề bài: [https://oj.vnoi.info/problem/qbselect](https://oj.vnoi.info/problem/qbselect) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Quy hoạch động theo cột. Trạng thái là mặt nạ 4 bit các ô được chọn trong cột: không có hai bit kề nhau (chỉ 8 mặt nạ hợp lệ), và mặt nạ của hai cột liên tiếp không được có bit chung. dp[s] = trọng lượng lớn nhất tới cột hiện tại khi cột này chọn mặt nạ s. O(n·8·8).

Tập chọn phải khác rỗng: nếu mọi số đều ≤ 0 thì đáp án là số lớn nhất trong bảng.

## Trạng thái

- Subtask có code: `sub2`
- Đã kiểm tra: mau+trau bitmask(500)
- Ghi chú: DP mat na 4 bit

## File

- `QBSELECT.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2006/Bai1_qbselect 300
```
