<script setup lang="ts">
import { computed, onBeforeMount, ref } from 'vue'
import { 
  criarModalidadeBolsa,
  obterModalidadeBolsa,
  atualizarModalidadeBolsa,
} from '../controllers/modalidadeBolsa'
import { useUiStore } from '@/stores/ui'
import type { ValidationResultFunction } from '@/utils/regras'
import { useRoute } from 'vue-router'

const route = useRoute()

const modo = computed<'criar' | 'editar'>(() => {
  if (route.params.id) {
    return 'editar'
  }
  return 'criar'
})

const ui = useUiStore()

const id = ref('')

const sigla = ref('')

const siglaDuasLetras: ValidationResultFunction = (novaSigla: string) => {
  if (/^[A-Z]{2}$/.test(novaSigla)) {
    return true
  }
  return 'A sigla deve conter duas letras maiúsculas.'
}

const regrasSigla = [siglaDuasLetras]

const siglaValida = ref(false)

const updateSiglaValida = (novoValor: boolean) => {
  siglaValida.value = novoValor
}

const nome = ref('')

const criar = async () => {
  if (!siglaValida.value) {
    ui.exibirAlerta({
      text: 'Por favor, corrija os campos incorretos.',
      color: 'error'
    })
    return false
  }

  const sucesso = await criarModalidadeBolsa({ Sigla: sigla.value, Nome: nome.value })
  if (sucesso) {
    sigla.value = ''
    nome.value = ''
  }
  return true
}

const atualizar = async () => {
  if (!siglaValida.value) {
    ui.exibirAlerta({
      text: 'Por favor, corrija os campos incorretos.',
      color: 'error'
    })
    return false
  }

  const sucesso = await atualizarModalidadeBolsa({
    Id: id.value,
    Sigla: sigla.value,
    Nome: nome.value
  })
  /* if (sucesso) {
    id.value = ''
    sigla.value = ''
    nome.value = ''
  } */
  return true
}

const dispatchBotao = async () => {
  if (modo.value === 'criar') {
    return await criar()
  }
  return await atualizar()
}

onBeforeMount(async () => {
  if (modo.value === 'editar') {
    const routeId: string = Array.isArray(route.params.id) ? route.params.id[0] : route.params.id
    const modBolsa = await obterModalidadeBolsa(routeId)
    id.value = modBolsa.Id
    sigla.value = modBolsa.Sigla
    nome.value = modBolsa.Nome
  }
})
</script>

<template>
  <card class="w-md">
    <!-- e possivel fazer mais validacao com, por exemplo, a biblioteca maska -->
    <text-input
      class="w-full"
      placeholder="Sigla"
      v-model="sigla"
      :rules="regrasSigla"
      @validationUpdate="updateSiglaValida"
    />

    <!-- deixando sem validacao para ilustrar erros retornados pelo backend -->
    <text-input
      class="w-full"
      placeholder="Nome"
      v-model="nome"
    />

    <div class="flex justify-end">
      <p-button
        @click="dispatchBotao"
      >
        {{ modo === 'criar' ? 'Registrar' : 'Atualizar' }}
      </p-button>
    </div>
  </card>
</template>
