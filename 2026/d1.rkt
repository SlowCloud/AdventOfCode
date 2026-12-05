#lang racket

; (define v (map string->number (file->lines "d1.txt")))
(define v '(57 57 55 57 76 78 57 45 43 78 43 76 43 78 57 45 57 76 43 43 76))

(define pairs (map
                (lambda (elem) (cons (length elem) (car elem)))
                (group-by identity (sort v <))))

(displayln (foldl * 1 (map cdr (take (sort pairs > #:key car) 3))))
(displayln (foldl * 1 (map cdr (take (sort pairs < #:key car) 3))))
