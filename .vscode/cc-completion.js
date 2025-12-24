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

// 内置函数 - 根据语法规范
const builtinFunctions = [
    // 数学函数
    '正弦', '余弦', '正切', '平方根', '幂', '绝对值', '圆周率', '四舍五入', '向上取整', '向下取整',
    // 字符串函数
    '字符串长度', '转大写', '转小写', '子字符串', '查找', '替换', '分割', '连接', '修剪',
    // 输入输出函数
    '读取文件', '写入文件', '追加文件', '读取行', '打印', '换行打印',
    // 时间日期函数
    '当前时间', '年', '月', '日', '时', '分', '秒', '格式化时间', '休眠',
    // 数组函数
    '数组长度', '添加元素', '移除末尾', '移除开头', '添加开头', '切片', '连接数组', '反转数组', '排序数组',
    // 类型转换函数
    '转数字', '转字符串', '转布尔', '是数字', '是字符串', '是布尔', '是数组',
    // 其他
    '输出', '长度'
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
