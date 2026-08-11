/**
 * arquivo controller trata da parte de erros e interface de usuario
 */
import {
  criarAreaTecnica as _criarAreaTecnica,
  listarAreaTecnica as _listarAreaTecnica,
  obterAreaTecnica as _obterAreaTecnica,
  atualizarAreaTecnica as _atualizarAreaTecnica,
  excluirAreaTecnica as _excluirAreaTecnica,
} from '../api/areaTecnica'
import type { AreaTecnica, AreaTecnicaCreateReq } from '../types/areaTecnica'
import { useUiStore } from '@/stores/ui'
import { AxiosError } from 'axios'

export const listarAreaTecnica = async () => {
  try {
    const { data } = await _listarAreaTecnica()
    return data.value
  } catch (error) {
    throw error
  }
}

export const criarAreaTecnica = async (areaTecnica: AreaTecnicaCreateReq) => {
  const ui = useUiStore()

  try {
    const { data } = await _criarAreaTecnica(areaTecnica)

    ui.exibirAlerta({
      text: data.message,
      color: 'success'
    })

    return true

  } catch (error) {
    if (
      error instanceof AxiosError &&
      error.response?.status === 400 &&
      error.response.data.errors
    ) {
      ui.exibirAlertas(
        error.response.data.errors
          .map((err: { mensagem: string }) => ({ text: err.mensagem, color: 'error' }))
      )

      return false

    } else {
      throw error
    }
  }
}

export const obterAreaTecnica = async (id: string) => {
  try {
    const data = await _obterAreaTecnica(id)
    return data
  } catch (error) {
    throw error
  }
}

export const atualizarAreaTecnica = async (areaTecnica: AreaTecnica) => {
  try {
    const { data } = await _atualizarAreaTecnica(areaTecnica)
    return true
  } catch (error) {
    throw error
  }
}

export const excluirAreaTecnica = async (id: string) => {
  try {
    const { data } = await _excluirAreaTecnica(id)
    return true
  } catch (error) {
    throw error
  }
}

export const excluirAreasTecnicas = async (ids: string[]) => {
  try {
    for (const id of ids) {
      const sucesso = await excluirAreaTecnica(id)
    }
    return true
  } catch (error) {
    throw error
  }
}