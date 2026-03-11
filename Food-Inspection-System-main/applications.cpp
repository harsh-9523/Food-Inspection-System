#include "applications.h"
#include "ui_applications.h"

Applications::Applications(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Applications)
{
    ui->setupUi(this);
}

Applications::~Applications()
{
    delete ui;
}
