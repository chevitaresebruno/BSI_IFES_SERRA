/**
 * Este arquivo é a fonte de verdade (source of truth)
 * do módulo
 */
import { type RouteRecordRaw } from 'vue-router'
import { routes as _routes } from './routes'



export const routes: RouteRecordRaw[] = [
  {
    path: '/modalidadebolsa',
    children: _routes,
  }
]