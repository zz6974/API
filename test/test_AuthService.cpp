#include <iostream>
#include <api/app/service/AuthService.h>
//g++ -I..\Include .\test_AuthService.cpp ..\src\api\app\service\AuthService.cpp -o test.exe
//  -I..\Include : 表示编译测试文件所包含的头文件
int main() {
    api::app::AuthService auth("123" , "123");

    auto first = auth.Authenticate("123", "12");
    if (first.IsFail()) {
        std::cout << "FAIL: " << std::endl;
    }
    auto second = auth.Authenticate("123", "123");
    if (second.IsOk()) {
        std::cout << "OK: " << std::endl;
    }
    std::cout << "Program finished." << std::endl;
}