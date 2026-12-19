# VOI 18 Bài 1 - Robot

Đề bài: [https://oj.vnoi.info/problem/voi18_robot](https://oj.vnoi.info/problem/voi18_robot) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Vật cản chỉ nằm trong mê cung N×N, nên ngoài hộp [0, N+1]² robot luôn đi thẳng. Nếu robot bắt đầu ngoài hộp: nó đi lên, chỉ vào được hộp khi đang ở ngay dưới hộp; nhảy thẳng tới điểm vào (hoặc trả lời luôn nếu S hết trước).

Trong hộp có tối đa (N+2)²·4 trạng thái (ô, hướng). Mô phỏng từng giây và nhớ thời điểm đầu tiên gặp mỗi trạng thái; khi gặp lại thì robot đã vào chu trình, lấy số giây còn lại modulo độ dài chu trình. Khi robot ra khỏi hộp, nó đi thẳng mãi mãi: cộng thẳng S còn lại theo hướng hiện tại.

Sub 1 (S ≤ 1e5): mô phỏng trực tiếp.

## Trạng thái

- Subtask có code: `sub1,sub2`
- Đã kiểm tra: mau+trau mo phong(600x2)+lon
- Ghi chú: chu trinh trang thai

## File

- `ROBOT.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2018/Bai1_voi18_robot 300
```
