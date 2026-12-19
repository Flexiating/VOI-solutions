# VOI 23 Bài 1 - Chuỗi ADN

Đề bài: [https://oj.vnoi.info/problem/voi23_adn](https://oj.vnoi.info/problem/voi23_adn) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Số đoạn phức tạp = tổng số đoạn − số đoạn chỉ có một loại kí tự. Nên cần làm lớn nhất Σ len·(len+1)/2 trên các run.

- Khối '?' nằm giữa hai kí tự giống nhau: điền hết bằng kí tự đó để gộp hai run.

- Khối '?' ở đầu hoặc cuối: cho vào run kề nó.

- Khối '?' giữa hai kí tự khác nhau: hàm len·(len+1)/2 lồi, nên chia ra hai phía không bao giờ tốt hơn cho hết một phía. Quy hoạch động hai trạng thái (khối trước đã cho run hiện tại hay chưa), O(N).

Sub 1–2: thử mọi cách điền.

## Trạng thái

- Subtask có code: `sub12,sub5`
- Đã kiểm tra: mau+trau(400x2)+lon
- Ghi chú: DP loi

## File

- `ADN.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2023/Bai1_voi23_adn 300
```
