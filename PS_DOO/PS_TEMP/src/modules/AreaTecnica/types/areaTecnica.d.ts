export type AreaTecnica = {
  Nome: string
  Descricao: string
  Id: string
}

export type AreaTecnicaCreateReq = Pick<AreaTecnica, "Nome" | "Descricao">

export type AreaTecnicaListRes = {
  "@odata.context": string
  value: AreaTecnica[]
}

export type AreaTecnicaCreateRes = {
  statusCode: number
  uri: string
  message: string
}

export type AreaTecnicaGetRes = AreaTecnicaListRes

export type AreaTecnicaUpdateRes = {
  statusCode: number
  message: string
}

export type AreaTecnicaDeleteRes = AreaTecnicaUpdateRes