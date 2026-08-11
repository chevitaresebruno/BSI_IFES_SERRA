import type { RouteRecordRaw } from 'vue-router'
import Listar from '../views/Listar.vue'
import Criar from '../views/Criar.vue'

export const routes: RouteRecordRaw[] = [
  {
    name: 'areatecnica-home',
    path: 'home',
    component: Listar,
  },
  {
    name: 'areatecnica-criar',
    path: 'criar/:id?',
    component: Criar,
  }
]
