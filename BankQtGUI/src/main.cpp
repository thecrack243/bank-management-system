#include "mainwindow.h"
#include <QApplication>
#include <QStyleFactory>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // Set Fusion style as base
    app.setStyle(QStyleFactory::create("Fusion"));

    // Dark navy color palette matching your Tkinter design
    QPalette palette;
    palette.setColor(QPalette::Window, QColor(15, 20, 25));         // #0f1419
    palette.setColor(QPalette::WindowText, QColor(248, 250, 252));  // #f8fafc
    palette.setColor(QPalette::Base, QColor(30, 41, 59));           // #1e293b
    palette.setColor(QPalette::AlternateBase, QColor(15, 23, 42));  // #0f172a
    palette.setColor(QPalette::ToolTipBase, QColor(30, 41, 59));
    palette.setColor(QPalette::ToolTipText, QColor(248, 250, 252));
    palette.setColor(QPalette::Text, QColor(248, 250, 252));
    palette.setColor(QPalette::Button, QColor(30, 41, 59));
    palette.setColor(QPalette::ButtonText, QColor(248, 250, 252));
    palette.setColor(QPalette::BrightText, QColor(239, 68, 68));    // #ef4444
    palette.setColor(QPalette::Highlight, QColor(59, 130, 246));    // #3b82f6
    palette.setColor(QPalette::HighlightedText, QColor(255, 255, 255));
    palette.setColor(QPalette::Link, QColor(59, 130, 246));
    palette.setColor(QPalette::LinkVisited, QColor(139, 92, 246));
    app.setPalette(palette);

    // Global stylesheet
    app.setStyleSheet(R"(
        /* Main window */
        QMainWindow {
            background-color: #0f1419;
        }

        /* Cards / Group boxes */
        QGroupBox {
            background-color: #1e293b;
            border: 1px solid #334155;
            border-radius: 8px;
            margin-top: 12px;
            padding: 16px;
            font-weight: bold;
            color: #94a3b8;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 12px;
            padding: 0 8px;
            color: #e2e8f0;
        }

        /* Buttons */
        QPushButton {
            background-color: #3b82f6;
            color: white;
            border: none;
            padding: 10px 24px;
            border-radius: 6px;
            font-weight: bold;
            font-size: 13px;
        }
        QPushButton:hover {
            background-color: #2563eb;
        }
        QPushButton:pressed {
            background-color: #1d4ed8;
        }
        QPushButton:disabled {
            background-color: #475569;
            color: #94a3b8;
        }
        QPushButton#secondaryButton {
            background-color: #334155;
        }
        QPushButton#secondaryButton:hover {
            background-color: #475569;
        }
        QPushButton#dangerButton {
            background-color: #ef4444;
        }
        QPushButton#dangerButton:hover {
            background-color: #dc2626;
        }
        QPushButton#successButton {
            background-color: #10b981;
        }
        QPushButton#successButton:hover {
            background-color: #059669;
        }

        /* Input fields */
        QLineEdit, QComboBox, QSpinBox, QDoubleSpinBox {
            background-color: #0f172a;
            color: #f8fafc;
            border: 1px solid #334155;
            padding: 10px 12px;
            border-radius: 6px;
            font-size: 13px;
        }
        QLineEdit:focus, QComboBox:focus, QSpinBox:focus, QDoubleSpinBox:focus {
            border: 2px solid #3b82f6;
        }
        QLineEdit::placeholder {
            color: #64748b;
        }

        /* Combo box dropdown */
        QComboBox::drop-down {
            border: none;
            width: 30px;
        }
        QComboBox::down-arrow {
            image: none;
            border-left: 5px solid transparent;
            border-right: 5px solid transparent;
            border-top: 5px solid #94a3b8;
        }
        QComboBox QAbstractItemView {
            background-color: #1e293b;
            color: #f8fafc;
            border: 1px solid #334155;
            selection-background-color: #3b82f6;
        }

        /* Tables */
        QTableWidget {
            background-color: #1e293b;
            color: #f8fafc;
            border: 1px solid #334155;
            border-radius: 8px;
            gridline-color: #334155;
            outline: none;
        }
        QTableWidget::item {
            padding: 8px 12px;
            border-bottom: 1px solid #334155;
        }
        QTableWidget::item:selected {
            background-color: #3b82f6;
            color: white;
        }
        QTableWidget::item:hover {
            background-color: #334155;
        }
        QHeaderView::section {
            background-color: #1e293b;
            color: #94a3b8;
            padding: 12px;
            border: none;
            border-bottom: 2px solid #334155;
            font-weight: bold;
            font-size: 12px;
            text-transform: uppercase;
        }
        QHeaderView::section:hover {
            background-color: #334155;
        }

        /* Scrollbars */
        QScrollBar:vertical {
            background-color: #0f172a;
            width: 10px;
            border-radius: 5px;
        }
        QScrollBar::handle:vertical {
            background-color: #475569;
            border-radius: 5px;
            min-height: 30px;
        }
        QScrollBar::handle:vertical:hover {
            background-color: #64748b;
        }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {
            height: 0px;
        }
        QScrollBar:horizontal {
            background-color: #0f172a;
            height: 10px;
            border-radius: 5px;
        }
        QScrollBar::handle:horizontal {
            background-color: #475569;
            border-radius: 5px;
            min-width: 30px;
        }

        /* Labels */
        QLabel {
            color: #94a3b8;
            font-size: 13px;
        }
        QLabel#titleLabel {
            color: #f8fafc;
            font-size: 28px;
            font-weight: bold;
        }
        QLabel#subtitleLabel {
            color: #64748b;
            font-size: 14px;
        }
        QLabel#statNumber {
            color: #f8fafc;
            font-size: 32px;
            font-weight: bold;
        }
        QLabel#statLabel {
            color: #94a3b8;
            font-size: 12px;
            text-transform: uppercase;
        }
        QLabel#logoLabel {
            color: #f8fafc;
            font-size: 22px;
            font-weight: bold;
        }

        /* Text edit / log */
        QTextEdit {
            background-color: #0f172a;
            color: #94a3b8;
            border: 1px solid #334155;
            border-radius: 6px;
            padding: 10px;
            font-family: 'Consolas', 'Monaco', monospace;
            font-size: 12px;
        }

        /* Frame / cards */
        QFrame#cardFrame {
            background-color: #1e293b;
            border: 1px solid #334155;
            border-radius: 8px;
        }

        /* Splitter */
        QSplitter::handle {
            background-color: #334155;
        }
        QSplitter::handle:horizontal {
            width: 2px;
        }
        QSplitter::handle:vertical {
            height: 2px;
        }
    )");

    MainWindow window;
    window.show();

    return app.exec();
}
