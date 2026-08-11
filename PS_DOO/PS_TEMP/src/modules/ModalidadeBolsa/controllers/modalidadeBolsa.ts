/**
 * arquivo controller trata da parte de erros e interface de usuario
 */
import { AxiosError } from 'axios'
import {
  criarModalidadeBolsa as _criarModalidadeBolsa,
  listarModalidadesBolsa as _listarModBolsa,
  obterModalidadeBolsa as _obterModalidadeBolsa,
  atualizarModalidadeBolsa as _atualizarModalidadeBolsa,
  excluirModalidadeBolsa as _excluirModalidadeBolsa
} from '../api/modalidadeBolsa'
import type { ModalidadeBolsa, ModalidadeBolsaCreateReq } from '../types/modalidadeBolsa'
import { useUiStore } from '@/stores/ui'


export const listarModalidadesBolsa = async () => {
  try {
    const { data } = await _listarModBolsa()
    return data.value
  } catch (error) {
    throw error
  }
}

export const criarModalidadeBolsa = async (modBolsa: ModalidadeBolsaCreateReq) => {
  const ui = useUiStore()

  try {
    const { data } = await _criarModalidadeBolsa(modBolsa)
    ui.exibirAlerta({
      text: data.message,
      color: 'success'
    })
    return true
  } catch (error) {
    // definindo muito especificamente os erros que estao sendo tratados,
    // para que seja mais facil encontrar um erro inesperado
    if (
      error instanceof AxiosError &&
      error.response?.status === 400 &&
      error.response.data.errors
    ) {
      ui.exibirAlertas(
        error.response.data.errors
          .map((err: {mensagem: string}) => ({ text: err.mensagem, color: 'error' }))
      )
      return false
    } else {
      throw error
    }
  }
}

export const obterModalidadeBolsa = async (id: string) => {
  try {
    const data = await _obterModalidadeBolsa(id)
    return data
  } catch (error) {
    throw error
  }
}

export const atualizarModalidadeBolsa = async (modBolsa: ModalidadeBolsa) => {
  try {
    const { data } = await _atualizarModalidadeBolsa(modBolsa)
    return true
  } catch (error) {
    throw error
  }
}

export const excluirModalidadeBolsa = async (id: string) => {
  try {
    const { data } = await _excluirModalidadeBolsa(id)
    return true
  } catch (error) {
    throw error
  }
}

export const excluirModalidadeBolsas = async (ids: string[]) => {
  try {
    for (const id of ids) {
      const sucesso = await excluirModalidadeBolsa(id)
    }
    return true
  } catch (error) {
    throw error
  }
}