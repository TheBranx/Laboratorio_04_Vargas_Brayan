#pragma once
#include "CoreMinimal.h"

// utilizo templates para que mi nodo pueda almacenar cualquier tipo de dato, en este caso guardara los bloques de mi escenario
template <typename T>
class Nodo
{
public:
	// declaro una variable para guardar el dato y un puntero clave para enlazar este nodo con el siguiente
	T Dato;
	Nodo<T>* Siguiente;

	// en mi constructor inicializo el nodo asignandole el dato recibido y aseguro que el puntero siguiente arranque nulo
	Nodo(T EnDato) : Dato(EnDato), Siguiente(nullptr) {}
};

// defino la clase principal de mi contenedor personalizado utilizando la logica de una lista enlazada simple
template <typename T>
class ListaEnlazada
{
private:
	// mantengo estos punteros privados para controlar estrictamente donde inicia (cabeza) y donde termina (cola) mi lista
	Nodo<T>* Cabeza;
	Nodo<T>* Cola;

public:
	// al instanciar mi lista me aseguro de que arranque completamente vacia
	ListaEnlazada() : Cabeza(nullptr), Cola(nullptr) {}

	// programo el destructor para que llame a mi funcion de limpieza y asi evitar fugas de memoria (memory leaks)
	~ListaEnlazada() { Vaciar(); }

	// esta es mi funcion principal para agregar los bloques de las paredes al final de mi estructura
	void Insertar(T Elemento)
	{
		// reservo espacio en la memoria dinamica para crear un nuevo nodo
		Nodo<T>* NuevoNodo = new Nodo<T>(Elemento);

		// si mi lista esta vacia, este nodo se convierte tanto en el inicio como en el final
		if (!Cabeza)
		{
			Cabeza = NuevoNodo;
			Cola = NuevoNodo;
		}
		else
		{
			// si ya tengo elementos, agarro la cola actual, la enlazo al nuevo nodo y actualizo la cola
			Cola->Siguiente = NuevoNodo;
			Cola = NuevoNodo;
		}
	}

	// con esta funcion recorro mi lista nodo por nodo utilizando delete para liberar la memoria dinamica correctamente
	void Vaciar()
	{
		Nodo<T>* Actual = Cabeza;
		while (Actual != nullptr)
		{
			Nodo<T>* SiguienteActual = Actual->Siguiente;
			delete Actual;
			Actual = SiguienteActual;
		}
		Cabeza = nullptr;
		Cola = nullptr;
	}

	// finalmente expongo esta funcion publica para devolver el primer nodo y asi poder iterar la lista desde otras clases si es necesario
	Nodo<T>* GetCabeza() const { return Cabeza; }
};