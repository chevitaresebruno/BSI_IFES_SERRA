/**
 * arquivo de api trata da parte de requisicao e suas configuracoes
 */
import adminApi, { adminApiConfig } from '@/api/admin'
import type {
  ModalidadeBolsa,
  ModalidadeBolsaListRes,
  ModalidadeBolsaCreateRes,
  ModalidadeBolsaCreateReq,
  ModalidadeBolsaGetRes,
  ModalidadeBolsaUpdateRes,
  ModalidadeBolsaDeleteRes
} from '../types/modalidadeBolsa.d.ts'



const modBolsaReqConfig = {
  baseURL: adminApiConfig.baseURL + 'modalidadebolsa/modalidadebolsa'
}


export const listarModalidadesBolsa = async () => {
  return await adminApi.get<ModalidadeBolsaListRes>('/', modBolsaReqConfig)
}

export const criarModalidadeBolsa = async (modBolsa: ModalidadeBolsaCreateReq) => {
  return await adminApi.post<ModalidadeBolsaCreateRes>('/', modBolsa, modBolsaReqConfig)
}

export const obterModalidadeBolsa = async (id: string) => {
  const res = await adminApi.get<ModalidadeBolsaGetRes>('/' + id, modBolsaReqConfig)
  return res.data.value[0]
}

export const atualizarModalidadeBolsa = async (modBolsa: ModalidadeBolsa) => {
  return await adminApi.put<ModalidadeBolsaUpdateRes>('/' + modBolsa.Id, modBolsa, modBolsaReqConfig)
}

export const excluirModalidadeBolsa = async (id: string) => {
  return await adminApi.delete<ModalidadeBolsaDeleteRes>('/' + id, modBolsaReqConfig)
}