#ifndef APPLICATIONS_H
#define APPLICATIONS_H

#include <QWidget>

namespace Ui {
class Applications;
}

class Applications : public QWidget
{
    Q_OBJECT

public:
    explicit Applications(QWidget *parent = nullptr);
    ~Applications();

private:
    Ui::Applications *ui;
};

#endif // APPLICATIONS_H
