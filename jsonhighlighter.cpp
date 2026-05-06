#include "jsonhighlighter.h"
#include <QTextBlock>

JsonHighlighter::JsonHighlighter(QTextDocument *parent)
    : QSyntaxHighlighter(parent)
{
    // Keywords (JSON literals)
    keywordFormat.setForeground(Qt::darkBlue);
    keywordFormat.setFontWeight(QFont::Bold);
    const QString keywordPatterns[] = {
        QStringLiteral("\\btrue\\b"),
        QStringLiteral("\\bfalse\\b"),
        QStringLiteral("\\bnull\\b")
    };

    for (const QString &pattern : keywordPatterns) {
        HighlightingRule rule;
        rule.pattern = QRegularExpression(pattern);
        rule.format = keywordFormat;
        highlightingRules.append(rule);
    }

    // Strings
    stringFormat.setForeground(Qt::darkGreen);
    HighlightingRule stringRule;
    stringRule.pattern = QRegularExpression(QStringLiteral("\"(?:[^\"\\\\]|\\\\.)*\""));
    stringRule.format = stringFormat;
    highlightingRules.append(stringRule);

    // Numbers
    numberFormat.setForeground(Qt::darkMagenta);
    HighlightingRule numberRule;
    numberRule.pattern = QRegularExpression(QStringLiteral("\\b-?\\d+(?:\\.\\d+)?(?:[eE][+-]?\\d+)?\\b"));
    numberRule.format = numberFormat;
    highlightingRules.append(numberRule);

    // Brackets and colons
    bracketFormat.setForeground(Qt::darkGray);
    const QString bracketPatterns[] = {
        QStringLiteral("[{}\\[\\]]"),
        QStringLiteral(":")
    };
    for (const QString &pattern : bracketPatterns) {
        HighlightingRule rule;
        rule.pattern = QRegularExpression(pattern);
        rule.format = bracketFormat;
        highlightingRules.append(rule);
    }

    // Comments (single-line // and multi-line /* */)
    commentFormat.setForeground(Qt::gray);
    commentFormat.setFontItalic(true);

    // Single-line comments
    HighlightingRule singleLineCommentRule;
    singleLineCommentRule.pattern = QRegularExpression(QStringLiteral("//[^\n]*"));
    singleLineCommentRule.format = commentFormat;
    highlightingRules.append(singleLineCommentRule);

    // Multi-line comments (handled separately in highlightBlock)
    commentStartExpression = QRegularExpression(QStringLiteral("/\\*"));
    commentEndExpression = QRegularExpression(QStringLiteral("\\*/"));
}

void JsonHighlighter::highlightBlock(const QString &text)
{
    // Apply standard rules
    for (const HighlightingRule &rule : std::as_const(highlightingRules)) {
        QRegularExpressionMatchIterator matchIterator = rule.pattern.globalMatch(text);
        while (matchIterator.hasNext()) {
            QRegularExpressionMatch match = matchIterator.next();
            setFormat(match.capturedStart(), match.capturedLength(), rule.format);
        }
    }

    // Handle multi-line comments
    setCurrentBlockState(0);

    int startIndex = 0;
    if (previousBlockState() != 1) {
        startIndex = text.indexOf(commentStartExpression);
    }

    while (startIndex >= 0) {
        QRegularExpressionMatch match = commentEndExpression.match(text, startIndex);
        int endIndex = match.capturedStart();
        int commentLength = 0;

        if (endIndex == -1) {
            setCurrentBlockState(1);
            commentLength = text.length() - startIndex;
        } else {
            commentLength = endIndex - startIndex + match.capturedLength();
        }

        setFormat(startIndex, commentLength, commentFormat);
        startIndex = text.indexOf(commentStartExpression, startIndex + commentLength);
    }
}
