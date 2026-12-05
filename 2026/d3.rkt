#lang racket

(define board (file->lines "d3.txt"))

(define (check board size x y offset)
  (define (sharp? r c) (char=? (string-ref (list-ref board r) c) #\#))
  (if (and (sharp? x (+ y offset))
           (sharp? (+ x offset) (+ y size))
           (sharp? (+ x size (- offset)) y)
           (sharp? (+ x size) (+ y size (- offset)))) 1 0))

; (define (calc board R C)
;   (for*/sum ([i (in-range R)]
;              [j (in-range C)]
;              [size (in-range 2 (min (- R i) (- C j)))]
;              [offset (in-range size)])
;       (check board size i j offset)))
(define (calc board R C)
  (for*/sum ([i (in-range R)]
             [j (in-range C)]
             [size (in-range 2 (min (- R i) (- C j)))]
             [offset (in-range size)])
      (check board size i j offset)))
;; 굉장히 느림

(define R (length board))
(define C (string-length (car board)))
(display (calc board R C))
