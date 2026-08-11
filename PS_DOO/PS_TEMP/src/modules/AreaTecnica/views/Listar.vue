<script setup lang="ts">
import { ref, onBeforeMount } from 'vue'
import { useRouter } from 'vue-router'
import { useUiStore } from '@/stores/ui'
import {
  listarAreaTecnica,
  excluirAreasTecnicas,
} from '../controllers/areaTecnica'
import type { AreaTecnica } from '../types/areaTecnica'



const ui = useUiStore()
const headers = [
  { value: 'Nome', title: 'Nome' },
  { value: 'Descricao', title: 'Descrição' }
]
const items = ref<AreaTecnica[]>([])

const carregarAreasTecnicas = async () => {
  const areaTecnica = await listarAreaTecnica()
  items.value = areaTecnica
}

const router = useRouter()
const editarAreaTecnica = (areaTec: AreaTecnica) => {
  router.push({ name: 'areatecnica-criar', params: { id: areaTec.Id }})
}

const excluirAreasTec = async (areasTec: AreaTecnica[]) => {
  const ids = areasTec.map((a) => a.Id)
  await excluirAreasTecnicas(ids)
  await carregarAreasTecnicas()
}

onBeforeMount(carregarAreasTecnicas)
</script>

<template>
  <data-table
    :headers="headers"
    :items="items"
    @editar="editarAreaTecnica"
    @excluir="excluirAreasTec"
  />
</template>
