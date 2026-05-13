//
// Created by imremali on 5/13/2026.
//

#ifndef SIMULATION_PRACTICE_2026_OOP_UI_H
#define SIMULATION_PRACTICE_2026_OOP_UI_H
#include "service.h"
#include <iostream>
#include <QWidget>
#include <QListWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QPushButton>
#include <QMessageBox>
class UI:public QWidget {
    Q_OBJECT
    Service& service;
    std::vector<Skirt> displayedSkirts;
    QListWidget* skirtsList = new QListWidget;
    QPushButton* rentButton = new QPushButton("Rent skirt");
    QPushButton* sortBySizeButton = new QPushButton("Sort by size");
    QPushButton* sortByPriceButton = new QPushButton("Sort by price");
    QPushButton* unsortedButton = new QPushButton("Unsorted");
public:
    UI(Service& service):service{service} {
        auto* mainLayout = new QHBoxLayout(this);
        auto* buttonsLayout = new QVBoxLayout;
        mainLayout->addWidget(skirtsList);
        mainLayout->addLayout(buttonsLayout);

        buttonsLayout->addWidget(rentButton);
        buttonsLayout->addWidget(sortBySizeButton);
        buttonsLayout->addWidget(sortByPriceButton);
        buttonsLayout->addWidget(unsortedButton);
        connect();


        populateList(this->service.getAll());
    }

    void connect() {
        QObject::connect(skirtsList, &QListWidget::itemSelectionChanged,[this]() {
            int index = getSelectedIndex();
            std::cout<<index;
        });

        QObject::connect(rentButton,&QPushButton::clicked,[this]() {
            int index = getSelectedIndex();
            if (index==-1) {
                return;
            }
            try {
                Skirt element = displayedSkirts.at(index);
                service.rentSkirt(element.getID());
                populateList(service.getAll());
            }catch (std::runtime_error&e) {
                QMessageBox::warning(this,"Could not rent","Skirt unavailable");
            }
        });

        QObject::connect(sortByPriceButton,&QPushButton::clicked,[this]() {
            populateList(service.sortSkirtsByPrice());
        });

        QObject::connect(sortBySizeButton,&QPushButton::clicked,[this]() {
            populateList(service.sortSkirtsBySize());
        });
        QObject::connect(unsortedButton,&QPushButton::clicked,[this]() {
            populateList(service.getAll());
        });
    }

    int getSelectedIndex() {
        auto index = skirtsList->selectionModel()->selectedRows();
        if (index.empty()) {
            return -1;
        }
        return index.at(0).row();
    }

    void populateList(std::vector<Skirt> toDisplay) {
        displayedSkirts=toDisplay;
        skirtsList->clear();
        for (const Skirt& skirt:displayedSkirts) {
            std::string availability=skirt.isAvailable()?"available":"unavailable";
            std::string displayText = skirt.getDescription()+" "+ skirt.getSize()+" $"+std::to_string(skirt.getPrice())+" "+availability;
            auto*item = new QListWidgetItem(QString::fromStdString(displayText));
            item->setBackground(skirt.isAvailable()?Qt::green:Qt::red);
            skirtsList->addItem(item);
        }

    }
};
#endif //SIMULATION_PRACTICE_2026_OOP_UI_H
