# VOI 27 Bài 5 - Trang trí

Đề bài: [https://staging.minhfxb-cp.pages.dev/problems/voi-2027-decor](https://staging.minhfxb-cp.pages.dev/problems/voi-2027-decor) (đề không được chép vào repo này).

## Hướng dẫn

Theo dõi hai đại lượng.

- A = tổng vị trí các quả bóng + số cánh tay `R`. Gắp sang phải thì vị trí tăng 1 và mất một `R`; gắp sang trái thì ngược lại. Vậy A không đổi.

- B = tổng bình phương vị trí + 2 × tổng chỉ số các cánh tay `R`. Mỗi bước B tăng đúng 1, nên thời gian trình diễn là B lúc dừng trừ B lúc đầu.

- Lúc dừng, nếu tay i là `R` thì lần cuối hộp i đã gắp sang trái. Hộp i − 1 phải gắp nốt quả đó, và lần cuối cũng sang trái (nếu không hộp i lại có bóng), nên tay i − 1 cũng là `R`. Vậy các tay `R` là một đoạn đầu 1..k.

- Bóng ra bên trái nằm ở vị trí 0, E quả ra bên phải nằm ở vị trí N + 1. Từ A = E(N + 1) + k với 0 ≤ k ≤ N suy ra E và k, rồi B lúc dừng = E(N + 1)² + k(k + 1).

- Sub 1, 2: chạy đúng từng bước.

- Sub 5: mỗi lượt chỉ đổi một cánh tay nên cập nhật A, B trong O(1). B lớn hơn 64 bit, dùng `__int128`.

## Trạng thái

- Subtask có code: `sub12,sub5`
- Đã kiểm tra: mau+trau(400x2)+lon 0.03s
- Ghi chú: hai dai luong bat bien

## File

- `DECOR.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2027/Bai5_voi27_decor 300
```
