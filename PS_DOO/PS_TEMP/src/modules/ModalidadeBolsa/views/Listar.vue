<script setup lang="ts">
import { ref, onBeforeMount } from 'vue'
import { excluirModalidadeBolsas, listarModalidadesBolsa } from '../controllers/modalidadeBolsa'
import { useUiStore } from '@/stores/ui'
import type { ModalidadeBolsa } from '@/modules/ModalidadeBolsa/types/modalidadeBolsa'
import { useRouter } from 'vue-router'



const ui = useUiStore()
const headers = [
  { value: 'Sigla', title: 'Sigla' },
  { value: 'Nome', title: 'Nome' }
]
const items = ref<ModalidadeBolsa[]>([])

const carregarModBolsas = async () => {
  const modBolsas = await listarModalidadesBolsa()
  items.value = modBolsas
}

const router = useRouter()
const editarModBolsa = (modBolsa: ModalidadeBolsa) => {
  router.push({ name: 'modalidadebolsa-criar', params: { id: modBolsa.Id }})
}

const excluirModBolsas = async (modBolsas: ModalidadeBolsa[]) => {
  const ids = modBolsas.map((m) => m.Id)
  await excluirModalidadeBolsas(ids)
  await carregarModBolsas()
}

onBeforeMount(carregarModBolsas)
</script>

<template>
  <data-table
    :headers="headers"
    :items="items"
    @editar="editarModBolsa"
    @excluir="excluirModBolsas"
  />
</template>
