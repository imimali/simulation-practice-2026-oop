//
// Created by imremali on 5/13/2026.
//

#ifndef SIMULATION_PRACTICE_2026_OOP_UI_H
#define SIMULATION_PRACTICE_2026_OOP_UI_H
#include "service.h"
#include <QWidget>
#include <QListWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
class UI:public QWidget {
    Q_OBJECT
    Service& service;
    QListWidget* skirtsList = new QListWidget;
public:
    UI(Service& service):service{service} {
        auto* mainLayout = new QHBoxLayout(this);
        mainLayout->addWidget(skirtsList);

        populateList();

    }

    void populateList() {
        skirtsList->clear();
        for (const Skirt& skirt:service.getAll()) {
            std::string displayText = skirt.getDescription()+" "+ skirt.getSize()+" $"+std::to_string(skirt.getPrice());
            skirtsList->addItem(new QListWidgetItem(QString::fromStdString(displayText)));
        }
    }
};
#endif //SIMULATION_PRACTICE_2026_OOP_UI_H
