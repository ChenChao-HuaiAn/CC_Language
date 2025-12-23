// CC语言代码补全提供器
// 这是一个简单的代码补全示例

const vscode = require('vscode');

// CC语言关键字和类型
const keywords = [
    '如果', '否则', '当', '循环', '中断', '继续', '返回', '主程序',
    '函数', '变量', '打印', '输出', '长度',
    '与', '且', '或', '非'
];

const types = [
    '整数', '小数', '字符串', '布尔', '数组', '列表'
];

const literals = [
    '真', '假', '空'
];

// 内置函数
const builtinFunctions = [
    '打印', '输出', '长度', '计算平方', '阶乘'
];

// 创建补全项
function createCompletionItem(label, kind, detail, documentation) {
    const item = new vscode.CompletionItem(label, kind);
    item.detail = detail;
    item.documentation = new vscode.MarkdownString(documentation);
    return item;
}

// 激活函数
function activate(context) {
    console.log('CC语言代码补全已激活');
    
    // 注册补全提供器
    const provider = vscode.languages.registerCompletionItemProvider('cc', {
        provideCompletionItems(document, position, token, context) {
            const completions = [];
            
            // 添加关键字
            keywords.forEach(keyword => {
                completions.push(createCompletionItem(
                    keyword,
                    vscode.CompletionItemKind.Keyword,
                    '关键字',
                    `**${keyword}** - CC语言关键字`
                ));
            });
            
            // 添加类型
            types.forEach(type => {
                completions.push(createCompletionItem(
                    type,
                    vscode.CompletionItemKind.TypeParameter,
                    '类型',
                    `**${type}** - CC语言数据类型`
                ));
            });
            
            // 添加字面量
            literals.forEach(literal => {
                completions.push(createCompletionItem(
                    literal,
                    vscode.CompletionItemKind.Constant,
                    '字面量',
                    `**${literal}** - CC语言字面量值`
                ));
            });
            
            // 添加内置函数
            builtinFunctions.forEach(func => {
                completions.push(createCompletionItem(
                    func,
                    vscode.CompletionItemKind.Function,
                    '内置函数',
                    `**${func}** - CC语言内置函数`
                ));
            });
            
            return completions;
        }
    });
    
    context.subscriptions.push(provider);
}

// 导出模块
module.exports = {
    activate
};
