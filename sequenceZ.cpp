/*
 * Операции над последовательностями могут быть реализованы в разнообразных потомках абстрактного генератора
 */

template<class T> class Generator {
private:
	Ordinal currentIndex;
public:
	virtual T next() = 0;
	virtual bool hasNext() = 0;
	
	T get( Ordinal index ) {
		if( index <= currentIndex ) {
			throw ...;
		}
		while( hasNext() && index > currentIndex ) {
			++currentIndex;
			next();
		}
		if( !hasNext() ) { // по идее избыточно, т.к. эта же проверка должна быть в самом next()?
			throw ...;
		}
		
		return next();
	}
};

// "Комбинационные" подклассы генераторов могут работать либо с другими генераторами, либо с последовательностями
template<class T> class AppendGenerator {
private:
	Generator<T> *first;
	Generator<T> *second;
public:
	AppendGenerator( Generator<T> *first, Generator<T> *second ) ...
	
	override bool hasNext() { return first->hasNext() || second->hasNext() ); }
	
	override T next() { first->hasNext() ? return first->next() : second->next(); }

// при таком подходе класс последовательности не наследуется
template<class T> class LazySequence {
private:
	ArraySequence<T> buffer;
public:
	LazySequence( Generator<T> &&generator ) {...}
	
	T get( Ordinal index ) { generator->get(index); }
	
	LazySequence<T> *skip( Ordinal index ) { 
		return new LazySequence( 
			new SkipGenerator( index, this )
		); 
	}
}

/*
 * Операции над последовательностями могут быть реализованы в разнообразных потомках абстрактной последовательности,
 * а генераторы остаются только порождающими.
 * 
 * Данный подход опасен копипастом буферизации материализованной части последовательности, использовать с осторожностью. 
 */

template<class T> class Generator {
public:
	virtual T next() = 0;
	virtual T hasNext() = 0;
};

template<class T> class FibonacciGenerator {
private:
	T prev;
	T prevprev;
public:
	override T next() { prevprev = ...; prev = ...; return ...; }
};

template<class T> class LazySequence {
public:
	virtual T get( Ordinal index ) = 0;
	
	LazySequence<T> *skip( Ordinal index ) { return new SkipSequence( index, this ); }
}

// Последовательность, использующая генератор - всего лишь один из подклассов последовательности
template<class T> class GeneratorSequence {
public:
	override T get( Ordinal index ) { return generator->next(); }
	
	GeneratorSequence( Generator &generator ) {...}
};

template<class T> class SkipSequence {
public:
	SkipSequence( Ordinal skipIndex, LazySequence<T> *source ) ...
	override T get( Ordinal index ) { 
		return index < skipIndex ? source->get(index) : source->get( index+1);
	}
}
