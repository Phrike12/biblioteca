#pragma once
#include <type_traits>
#include "biblioteca/colecao.hpp"
#include "biblioteca/livro.hpp"
static_assert(std::is_abstract_v<ItemAcervo>, "ItemAcervo deve ser abstrata");
static_assert(std::has_virtual_destructor_v<ItemAcervo>, "base exige destrutor virtual");
static_assert(!std::is_copy_constructible_v<ItemAcervo>, "base nao se copia");
static_assert(sizeof(Emprestavel) == sizeof(void*), "interface nao tem dados");
static_assert(!std::is_abstract_v<Livro> && std::is_final_v<Livro>, "Livro concreto e final");
static_assert(std::is_convertible_v<Livro*, ItemAcervo*>, "Livro e um ItemAcervo");
static_assert(std::is_convertible_v<Livro*, Emprestavel*>, "Livro e Emprestavel");
static_assert(std::is_base_of_v<std::vector<std::unique_ptr<ItemAcervo>>, Colecao<ItemAcervo>>, "usa vector");
static_assert(!std::is_convertible_v<Colecao<ItemAcervo>*, std::vector<std::unique_ptr<ItemAcervo>>*>, "nao e um vector");
