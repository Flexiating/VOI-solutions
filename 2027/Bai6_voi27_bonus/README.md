# VOI 27 Bài 6 - Phần thưởng

Đề bài: [https://staging.minhfxb-cp.pages.dev/problems/voi-2027-bonus](https://staging.minhfxb-cp.pages.dev/problems/voi-2027-bonus) (đề không được chép vào repo này).

## Hướng dẫn

Bài tối ưu, chấm theo tỉ số T/G. Tính trước tổng của mọi hình vuông d × d bằng tổng tiền tố hai chiều.

- k = 1: thử mọi hình vuông.

- Còn lại: luyện kim trong 4 giây (đề cho 5 giây). Mỗi bước xê dịch một hình đang đặt hoặc đặt một hình ở chỗ ngẫu nhiên, bỏ các hình bị đè lên, và nếu đã đủ k hình mà chưa bỏ hình nào thì bỏ một hình ngẫu nhiên. Bước làm tăng tổng luôn được nhận, bước làm giảm được nhận với xác suất exp(delta / T), nhiệt độ T giảm dần.

- Trên 6 bảng cho sẵn trong đề, kết quả là 68764, 203444, 859833, 1021441, 1177448, 1327119, đều không thấp hơn G của giám khảo. Không có chứng minh là tốt nhất.

## Trạng thái

- Subtask có code: `sub1,full`
- Đã kiểm tra: mau+trau(300)+6 bang cho san: T >= G
- Ghi chú: luyen kim, khong chung minh toi uu; checker

## File

- `BONUS.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).
- `checker.cpp`: chấm khi bài có nhiều đáp án đúng.

```bash
tools/stress.sh 2027/Bai6_voi27_bonus 300
```
