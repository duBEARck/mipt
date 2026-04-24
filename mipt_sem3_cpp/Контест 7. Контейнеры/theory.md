КОНТЕЙНЕРЫ

1) Порядок:

    begin / end
    cbegin / cend     <- const
    * rbegin / rend   <- ревёрсное
    crbegin / crend

    begin указывает на первый, end указывает на следующий после последнего: [begin, end)

    для rbegin аналогично:
    rbegin на последний, rend на элемент перед первым

    пример:
        для дерева (map):                   begin - "самый левый", end - после "самого правого"
        для хэш-таблицы (unordered_map):    нет begin (unordered же)

2) функция find:
    find(begin, end, value)
    find_if(begin, end, pred)

3)    auto foo(...) -> return_type

    auto foo(int x){
        if(x%2 == 0){
            return 1
        }else{
            return 1.0
        }
    } // не скомпилируется, ибо тип должен быть фиксирован
    
    auto foo(int x) -> int { // а вот это сработает
        if(x%2 == 0){
            return 1
        }else{
            return 1.0
        }
    }

4) 
    class Grid{
        R operator()(...)cost{

        }
    };

    //тут не понял
