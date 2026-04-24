sf::Drawable{
    draw(...) = 0;
}

1) кнопка
Button: public Drawable{
    Button(st::Vector2f position,
           st::Vector2f size,
           std::ctring text,
           sf::Font font
           sf:: Color fontColor,
           unsigned fontsize, //поставить побольше
           sf::Color bgColor)
    sf::RectangleShape //для размера
    bool isClicked; // нажата ли
    bool isHovered; // наведён ли курсор на неё
};

2) для рисования кнопки
target.draw(shape, states);
target.draw(text, states);


3) для отслеживания 
update(RenderWindow&, sf::Event event)
//всё про эту штуку самому надо понять

4) что-то про while(true){} (связано с обработкой кнопки)
