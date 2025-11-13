#include <iostream>
#include <stack>
#include <string>
#include <sstream>
#include <stdexcept>
#include <cmath>
#include <vector>

class RPNCalculator {
private:
    std::stack<double> stack;
    
public:
    // 将数值压入栈
    void push(double value) {
        stack.push(value);
    }
    
    // 从栈中弹出数值
    double pop() {
        if (stack.empty()) {
            throw std::runtime_error("错误: 栈为空");
        }
        double value = stack.top();
        stack.pop();
        return value;
    }
    
    // 获取栈顶元素（不弹出）
    double peek() const {
        if (stack.empty()) {
            throw std::runtime_error("错误: 栈为空");
        }
        return stack.top();
    }
    
    // 执行计算操作
    void calculate(const std::string& operation) {
        if (operation == "+") {
            double b = pop();
            double a = pop();
            push(a + b);
        } else if (operation == "-") {
            double b = pop();
            double a = pop();
            push(a - b);
        } else if (operation == "*") {
            double b = pop();
            double a = pop();
            push(a * b);
        } else if (operation == "/") {
            double b = pop();
            if (b == 0) {
                throw std::runtime_error("错误: 除零错误");
            }
            double a = pop();
            push(a / b);
        } else if (operation == "sqrt") {
            double a = pop();
            if (a < 0) {
                throw std::runtime_error("错误: 负数不能开平方根");
            }
            push(std::sqrt(a));
        } else if (operation == "^") {
            double b = pop();
            double a = pop();
            push(std::pow(a, b));
        } else {
            throw std::runtime_error("错误: 未知操作符 '" + operation + "'");
        }
    }
    
    // 清空栈
    void clear() {
        while (!stack.empty()) {
            stack.pop();
        }
    }
    
    // 显示当前栈内容
    void displayStack() const {
        if (stack.empty()) {
            std::cout << "栈: 空" << std::endl;
            return;
        }
        
        std::cout << "栈: ";
        std::stack<double> temp = stack;
        std::vector<double> elements;
        
        while (!temp.empty()) {
            elements.push_back(temp.top());
            temp.pop();
        }
        
        for (auto it = elements.rbegin(); it != elements.rend(); ++it) {
            std::cout << *it << " ";
        }
        std::cout << std::endl;
    }
    
    // 检查栈是否为空
    bool isEmpty() const {
        return stack.empty();
    }
    
    // 获取栈大小
    size_t size() const {
        return stack.size();
    }
};

// 解析并执行RPN表达式
void evaluateRPNExpression(const std::string& expression, RPNCalculator& calculator) {
    std::istringstream iss(expression);
    std::string token;
    
    while (iss >> token) {
        if (token == "q" || token == "quit") {
            return;
        } else if (token == "c" || token == "clear") {
            calculator.clear();
            std::cout << "栈已清空" << std::endl;
        } else if (token == "d" || token == "display") {
            calculator.displayStack();
        } else if (token == "+" || token == "-" || token == "*" || token == "/" || 
                   token == "sqrt" || token == "^") {
            try {
                calculator.calculate(token);
            } catch (const std::exception& e) {
                std::cout << e.what() << std::endl;
            }
        } else {
            // 尝试解析为数字
            try {
                double value = std::stod(token);
                calculator.push(value);
            } catch (const std::exception&) {
                std::cout << "错误: 无法识别的输入 '" << token << "'" << std::endl;
            }
        }
    }
    
    // 显示最终结果
    if (!calculator.isEmpty()) {
        std::cout << "结果: " << calculator.peek() << std::endl;
    }
}

int main() {
    RPNCalculator calculator;
    std::string input;
    
    std::cout << "C++ RPN 计算器" << std::endl;
    std::cout << "支持的操作: +, -, *, /, sqrt, ^ (幂运算)" << std::endl;
    std::cout << "特殊命令: c/clear (清空栈), d/display (显示栈), q/quit (退出)" << std::endl;
    std::cout << "输入表达式 (例, '5 5 +'), 或 'q' 退出." << std::endl;
    
    while (true) {
        std::cout << "> ";
        std::getline(std::cin, input);
        
        if (input == "q" || input == "quit") {
            break;
        }
        
        if (!input.empty()) {
            evaluateRPNExpression(input, calculator);
        }
    }
    
    std::cout << "感谢使用RPN计算器!" << std::endl;
    return 0;
}
