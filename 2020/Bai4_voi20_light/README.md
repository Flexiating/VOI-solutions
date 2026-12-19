# VOI 20 Bài 4 - Giàn đèn

Đề bài: [https://oj.vnoi.info/problem/voi20_light](https://oj.vnoi.info/problem/voi20_light) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Mỗi công tắc chỉ cần bấm 0, 1 hoặc 2 lần (mod 3). Duyệt các ô theo hàng rồi theo cột: mọi công tắc ảnh hưởng tới ô (u, v) có góc trên trái đứng trước hoặc bằng (u, v), nên khi tới (u, v) mọi công tắc khác đã quyết định xong, trạng thái ô đã biết. Nếu (u, v) có công tắc thì số lần bấm bị ép bằng (T − trạng thái) mod 3; nếu không thì trạng thái phải bằng T. Thử cả hai màu đích T = 1, 2 và lấy kết quả nhỏ hơn.

Cộng hình chữ nhật bằng mảng hiệu 2 chiều và tính tổng tiền tố dần theo thứ tự duyệt. O(mn + k).

Sub 1: thử mọi số lần bấm.

## Trạng thái

- Subtask có code: `sub1,sub3`
- Đã kiểm tra: mau+trau moi so lan bam(500x2)+lon
- Ghi chú: tham lam bi ep

## File

- `LIGHT.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2020/Bai4_voi20_light 300
```
