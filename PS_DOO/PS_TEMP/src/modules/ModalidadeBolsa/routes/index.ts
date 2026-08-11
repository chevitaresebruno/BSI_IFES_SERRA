import { type RouteRecordRaw } from 'vue-router'
import Listar from '../views/Listar.vue'
import Criar from '../views/Criar.vue'


/**
 * note que aqui o campo 'meta.requiresAuth' eh adicionado a cada rota
 * do modulo, em vez de no modulo todo como eh feito em AreaTecnica
 * (veja index.ts do modulo). Se houver mais rotas que nao requerem
 * do que requerem autenticacao, a abordagem utilizada aqui eh mais
 * interessante
 */
export const routes: RouteRecordRaw[] = [
  {
    name: 'modalidadebolsa-home',
    path: 'home',
    component: Listar,
    meta: {
      requiresAuth: true
    }
  },
  {
    name: 'modalidadebolsa-criar',
    path: 'criar/:id?',
    component: Criar,
    meta: {
      requiresAuth: true
    }
  }
]