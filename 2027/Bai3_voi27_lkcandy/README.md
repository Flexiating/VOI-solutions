# VOI 27 Bài 3 - Kẹo may mắn

Đề bài: [https://staging.minhfxb-cp.pages.dev/problems/voi-2027-lkcandy](https://staging.minhfxb-cp.pages.dev/problems/voi-2027-lkcandy) (đề không được chép vào repo này).

## Hướng dẫn

Luôn có ít nhất K bạn may mắn khi và chỉ khi có ngưỡng u sao cho (số hộp vuông có ít nhất u viên) + (số hộp tròn có ít nhất S − u viên) ≥ N + K. Đủ: trong N cặp bất kỳ, chỉ tối đa N − K hộp không đạt ngưỡng nên ít nhất K cặp có cả hai hộp đạt. Cần: suy từ định lý König cho đồ thị các cặp có tổng nhỏ hơn S.

- Với u cố định, hộp vuông nâng được tới u khi a ≥ u và tốn max(0, u − x), hộp tròn tương tự với S − u. Lấy N + K hộp rẻ nhất.

- Với một cách chọn hộp cố định, chi phí là hàm lồi theo u và gấp khúc, nên chỉ cần thử u trong các giá trị x, a, S − y, S − b.

- Sub 1, 2: với mỗi u, tính lại mọi chi phí và lấy N + K số nhỏ nhất.

- Sub 6: quét u tăng dần và giữ N + K hộp đang chọn bằng heap. Khi u tăng, hộp vuông đắt lên còn hộp tròn rẻ đi, nên việc đổi chỗ chỉ đi một chiều (bỏ vuông lấy tròn) và tổng số lần đổi là O(N). Độ phức tạp O(N log N).

## Trạng thái

- Subtask có code: `sub12,sub6`
- Đã kiểm tra: mau+trau(1000x2)+lon 1.1s (5 truong hop N = 200000)
- Ghi chú: Hall/Konig + heap

## File

- `LKCANDY.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2027/Bai3_voi27_lkcandy 300
```
