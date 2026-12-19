# VOI 21 Bài 4 - Phần thưởng

Đề bài: [https://oj.vnoi.info/problem/voi21_bonus](https://oj.vnoi.info/problem/voi21_bonus) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Quy hoạch động từ phải sang trái: dp[i] = p_i + max dp[j] (j > i) qua hai loại bước.

- Bước theo nhãn: nhãn của j là tiền tố thực sự của nhãn i. Dựng trie tất cả nhãn, mỗi nút giữ max dp của các thẻ phía phải có nhãn kết thúc tại đó; với thẻ i đi dọc nhãn của nó (trừ nút cuối). Tổng O(tổng độ dài).

- Bước theo cặp may mắn: bestP[y] = max dp các thẻ phía phải có số y. Chia căn theo bậc: giá trị x có nhiều bạn (> √m) giữ sẵn H[x] = max bestP của các bạn, cập nhật mỗi khi bestP[y] tăng (y chỉ có ít bạn bậc lớn); giá trị bậc nhỏ duyệt trực tiếp. O(n√m).

Sub 1: O(n²) trực tiếp.

## Trạng thái

- Subtask có code: `sub1,sub3`
- Đã kiểm tra: mau+trau DFS(500x2)+ep nhanh bac lon(300)+lon 0.5s
- Ghi chú: trie + chia can

## File

- `BONUS.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2021/Bai4_voi21_bonus 300
```
