export type ValidationResult = string | boolean;
export type ValidationResultFunction = (value: any) => ValidationResult
// type ValidationResultFunction = (value: any) => ValidationResult


export const campoNecessario: ValidationResultFunction = (campo) => {
  if (!!campo) {
    return true
  }
  return 'Este campo é necessário.'
}

export const minimo3caracteres: ValidationResultFunction = (texto) => {
  if (texto.length >= 3) {
    return true
  }
  return 'Este campo deve possuir pelo menos 3 caracteres.'
}
// Note que cada regra é responsável por um tipo de validação, sem interseção.
export const caracteresEspeciais: ValidationResultFunction = (senha) => {
  if (/[!@#\$%\^]/.test(senha)) {
    return true
  }
  return 'A senha deve possuir caracteres especiais como: ! @ # $ % ^'
}
/*
A regra abaixo é um exemplo de regra ruim, é responsável tanto pelo
número de caracteres, quanto pela presença de caracteres especiais.
Isso dificulta a composição com outras regras, o que é necessário
quando a validação é mais complexas.

const regraRuim: ValidationRule = (senha) => {
  if ((!!senha) && senha.length >= 3 && /[!@#\$%\^]/.test(senha)) {
    return true
  } else if ((!senha) || senha.length < 3) {
    return 'Este campo deve possuir pelo menos 3 caracteres.'
  } else if (!/[!@#\$%\^]/.test(senha)) {
    return 'A senha deve possuir caracteres especiais como: ! @ # $ % ^'
  }
}
*/