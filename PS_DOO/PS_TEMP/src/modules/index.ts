import { type RouteRecordRaw } from 'vue-router'

import { routes as modBolsaRoutes } from './ModalidadeBolsa'
import { routes as areaTecRoutes } from './AreaTecnica'

export const routes: RouteRecordRaw[] = [
  ...modBolsaRoutes,
  ...areaTecRoutes,
]

