# VOI 21 Bài 5 - Rút gọn ma trận

Đề bài: [https://oj.vnoi.info/problem/voi21_rmat](https://oj.vnoi.info/problem/voi21_rmat) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Gộp hai hàng không làm đổi tổng của từng cột, gộp hai cột không làm đổi tổng từng hàng. Vậy thao tác theo hàng và theo cột độc lập: đáp số = (số hàng ít nhất) × (số cột ít nhất), mỗi chiều là bài 1 chiều trên dãy tổng: gộp hai số kề nhau bằng nhau thành tổng của chúng.

Bài 1 chiều: một đoạn gộp được thành một số v ≠ 0 thì mọi phần tử bằng v/2^t, tức cùng dấu và cùng phần lẻ o. Gọi nxt[k][i] = j nếu đoạn [i, j) gộp được thành o_i·2^k; nxt[k][i] = nxt[k−1][nxt[k−1][i]] khi đoạn sau có cùng phần lẻ (giống bài 262144). Số 0 chỉ gộp với số 0, cả dãy 0 liên tiếp gộp thành một. Cuối cùng f[j] = min f[i] + 1 qua các đoạn gộp được. O(L · log tổng).

Sub 1: thử mọi thứ tự gộp.

## Trạng thái

- Subtask có code: `sub1,sub5`
- Đã kiểm tra: mau+trau tim kiem tren ma tran(500x2)+trau 1 chieu(300)+lon 0.3s
- Ghi chú: doc lap hang/cot + 262144

## File

- `RMAT.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2021/Bai5_voi21_rmat 300
```
