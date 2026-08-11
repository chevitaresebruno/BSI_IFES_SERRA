export type ModalidadeBolsa = {
  Sigla: string
  Nome: string
  Id: Id
}

export type ModalidadeBolsaCreateReq = Pick<ModalidadeBolsa, "Sigla" | "Nome">


export type ModalidadeBolsaListRes = {
  "@odata.context": string
  value: ModalidadeBolsa[]
}

export type ModalidadeBolsaCreateRes = {
  statusCode: number
  uri: string
  message: string
}

export type ModalidadeBolsaGetRes = ModalidadeBolsaListRes


export type ModalidadeBolsaUpdateRes = {
  statusCode: number
  message: string
}

export type ModalidadeBolsaDeleteRes = ModalidadeBolsaUpdateRes