# AI 与来源记录

课程讲义《C++ Final Project · Project requirements and grading》第 2–10 页提供选题范围与评分要求。使用者提出让图书管理员配置自习室规模和座号、导入布局。项目使用虚构预约数据。

| 任务或文件 | 工具协助 | 已做的检查 |
|---|---|---|
| 选题与程序设计 | OpenAI Codex 协助拟定座位预约项目，设计学生菜单、座位与自习室两个类 | 核对单机离线、C++11 和六项主菜单操作 |
| main.cpp、Seat.h、StudyRoom.h、StudyRoom.cpp | Codex 生成初版和升级版源码，加入动态座号、过道、布局预览、旧数据读取与新存档 | 使用 Windows g++ 编译，并实测预约冲突、取消、保留预约和重启 |
| Librarian.cpp、expand.txt、sample.csv | Codex 编写管理员交互和示例表。使用 Windows 自带文件选择框和文件替换函数 | 已用文件名导入 TXT 和 CSV，测试容量不足与撤销。图形文件框验证到弹出窗口 |
| README.txt、DEMO.txt、TESTS.md | Codex 编写说明、演示提纲与测试记录，使用独立数据副本运行并检查结果 | 核对菜单输入、查询结果、存档与重启效果 |

项目使用 C++ 标准库和 Windows API。未复制第三方项目代码。

## 汇报与验证材料

OpenAI Codex 根据教学课件、项目源码和程序输出制作 StudyRoomPlus.pptx、DEMO.txt、Class_Roles.txt 及 Presentation_Tests.txt。在独立副本中测试两人接力操作、无效座号、满座、缩容和重启。图书馆和书桌图片来源见幻灯片第 1、11 页备注。
幻灯片第 3 页按学生端和管理员端划分汇报职责。下表已列出建议分工。本人实际实现与本人复测两栏由各自据实填写。

## 按实际分工补充

每位组员记录自己编写或修改了哪个行为、使用了哪些协助、亲自复测了什么。若引入其他代码，请补充来源和具体用途。个人手写伪代码和组内互评按课程要求另交。

| 组员 | 涉及的文件或函数 | 本人实际实现 | 工具或他人帮助 | 本人复测过程和结果 |
|---|---|---|---|---|
| 杨卓琪 | 预约与取消，Seat.h、StudyRoom.cpp |  | Codex 生成基础代码及测试示例 |  |
| 李彬 | 布局与存档，Librarian.cpp、StudyRoom.cpp |  | Codex 生成基础代码及测试示例 |  |
