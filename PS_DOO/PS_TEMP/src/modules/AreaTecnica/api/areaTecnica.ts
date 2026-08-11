/**
 * arquivo de api trata da parte de requisicao e suas configuracoes
 */
import adminApi, { adminApiConfig } from '@/api/admin'
import type {
  AreaTecnica,
  AreaTecnicaCreateReq,
  AreaTecnicaListRes,
  AreaTecnicaCreateRes,
  AreaTecnicaGetRes,
  AreaTecnicaUpdateRes,
  AreaTecnicaDeleteRes,
} from '../types/areaTecnica.d.ts'

const areaTecnicaReqConf = {
  baseURL: adminApiConfig.baseURL + 'importacaoedital/areatecnica',
}

export const listarAreaTecnica = async () => {
  return await adminApi.get<AreaTecnicaListRes>('/', areaTecnicaReqConf)
}

export const criarAreaTecnica = async (areaTecnica: AreaTecnicaCreateReq) => {
  return await adminApi.post<AreaTecnicaCreateRes>('/', areaTecnica, areaTecnicaReqConf)
}

export const obterAreaTecnica = async (id: string) => {
  const { data } = await adminApi.get<AreaTecnicaGetRes>('/' + id, areaTecnicaReqConf)
  return data.value[0]
}

export const atualizarAreaTecnica = async (areaTecnica: AreaTecnica) => {
  return await adminApi.put<AreaTecnicaUpdateRes>('/' + areaTecnica.Id, areaTecnica, areaTecnicaReqConf)
}

export const excluirAreaTecnica = async (id: string) => {
  return await adminApi.delete<AreaTecnicaDeleteRes>('/' + id, areaTecnicaReqConf)
}
