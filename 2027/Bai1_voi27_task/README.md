# VOI 27 Bài 1 - Công việc

Đề bài: [https://staging.minhfxb-cp.pages.dev/problems/voi-2027-task](https://staging.minhfxb-cp.pages.dev/problems/voi-2027-task) (đề không được chép vào repo này).

## Hướng dẫn

Một ngày bắt đầu từ việc i làm mọi việc từ i trở đi được nhân thêm một lần w. Vậy tổng lợi nhuận bằng tổng suf[i] trên các điểm bắt đầu của từng ngày, với suf[i] = w_i + … + w_N. Gọi f[i] là kết quả tốt nhất khi đã chia xong i việc đầu: f[i] = max(f[j] + suf[j + 1]) với i − R ≤ j ≤ i − L.

- Sub 1: R = N và w > 0 nên suf giảm dần. Mở nhiều ngày nhất có thể, mỗi ngày đúng L việc, ngày cuối làm phần còn lại.

- Sub 2, 3: DP O(N²).

- Sub 4: j chạy trong cửa sổ trượt, dùng hàng đợi đơn điệu trên f[j] + suf[j + 1], tổng O(N). Nhớ bỏ qua các j không chia được.

## Trạng thái

- Subtask có code: `sub1,sub23,sub4`
- Đã kiểm tra: mau+trau(400x3)+lon 0.05s
- Ghi chú: hang doi don dieu

## File

- `TASK.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2027/Bai1_voi27_task 300
```
