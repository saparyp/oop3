#include <iostream>
#include <memory>
#include "triangle.h"
#include "square.h"
#include "octagon.h"
#include "figure_array.h"

void printMenu() {
    std::cout << "\n Figure Management System " << std::endl;
    std::cout << "1. Add Triangle" << std::endl;
    std::cout << "2. Add Square" << std::endl;
    std::cout << "3. Add Octagon" << std::endl;
    std::cout << "4. Remove Figure" << std::endl;
    std::cout << "5. Print All Figures" << std::endl;
    std::cout << "6. Calculate Total Area" << std::endl;
    std::cout << "7. Clear All Figures" << std::endl;
    std::cout << "0. Exit" << std::endl;
    std::cout << "Choose an option: ";
}

int main() {
    FigureArray figureArray;
    int choice;
    
    do {
        printMenu();
        std::cin >> choice;
        
        try {
            switch (choice) {
                case 1: {
                    std::cout << "Enter 3 vertices (x1 y1 x2 y2 x3 y3): ";
                    auto triangle = std::make_shared<Triangle>();
                    std::cin >> *triangle;
                    figureArray.addFigure(triangle);
                    std::cout << "Triangle added successfully!" << std::endl;
                    break;
                }
                case 2: {
                    std::cout << "Enter 4 vertices (x1 y1 x2 y2 x3 y3 x4 y4): ";
                    auto square = std::make_shared<Square>();
                    std::cin >> *square;
                    figureArray.addFigure(square);
                    std::cout << "Square added successfully!" << std::endl;
                    break;
                }
                case 3: {
                    std::cout << "Enter 8 vertices (x1 y1 ... x8 y8): ";
                    auto octagon = std::make_shared<Octagon>();
                    std::cin >> *octagon;
                    figureArray.addFigure(octagon);
                    std::cout << "Octagon added successfully!" << std::endl;
                    break;
                }
                case 4: {
                    std::cout << "Enter index to remove: ";
                    size_t index;
                    std::cin >> index;
                    figureArray.removeFigure(index);
                    std::cout << "Figure removed successfully!" << std::endl;
                    break;
                }
                case 5: {
                    std::cout << "\n All Figures " << std::endl;
                    figureArray.printAll();
                    break;
                }
                case 6: {
                    double total = figureArray.totalArea();
                    std::cout << "Total area of all figures: " << total << std::endl;
                    break;
                }
                case 7: {
                    figureArray.clear();
                    std::cout << "All figures cleared!" << std::endl;
                    break;
                }
                case 0: {
                    std::cout << "Goodbye!" << std::endl;
                    break;
                }
                default: {
                    std::cout << "Invalid option!" << std::endl;
                    break;
                }
            }
        } catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << std::endl;
            std::cin.clear();
            std::cin.ignore(10000, '\n');
        }
        
    } while (choice != 0);
    
    return 0;
}