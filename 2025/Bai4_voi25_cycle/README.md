# VOI 25 Bài 4 - Vòng tròn

Đề bài: [https://oj.vnoi.info/problem/voi25_cycle](https://oj.vnoi.info/problem/voi25_cycle) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Hai lớp độc lập: tổng chi phí = chi phí đưa lớp Toán vào khối M ô liên tiếp bắt đầu s + chi phí đưa lớp Văn vào khối L ô bắt đầu t, với t nằm trong phần vòng tròn còn trống (cửa sổ dài N − M − L + 1, lấy min bằng deque). Chi phí đưa một nhóm vào khối trên vòng tròn = min theo c của Σ|F_i − c|, F_i = (số người ở 1..i) − (số ô của khối trong 1..i), c là trung vị.

- Sub 1–4: với mỗi s tính lại F và trung vị, O(N²).

- Sub 5, 6: dời khối từ s sang s + 1 chỉ cộng 1 vào đúng K giá trị F trong khối. Giữ hai BIT theo giá trị (trong khối lưu F − s nên tự tăng), trung vị chỉ tăng nên dùng con trỏ. Tổng O(N log N).

## Trạng thái

- Subtask có code: `sub1234,sub6`
- Đã kiểm tra: mau+trau(400x2)+lon 0.1s
- Ghi chú: median + BIT

## File

- `CYCLE.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2025/Bai4_voi25_cycle 300
```
