#!/bin/bash
# push_swap için basit test aracı: doğruluk (checker) + hız (operasyon sayısı).
#
# Kullanım:
#   ./speed_test.sh                 # varsayılan: 100 ve 500 sayı, 20 deneme, adaptive
#   ./speed_test.sh 100 500 1000    # kendi boyutlarını ver
#   ./speed_test.sh -t 30           # deneme sayısını değiştir (varsayılan 20)
#   ./speed_test.sh -s --medium     # zorla bir strateji kullan (--simple/--medium/--complex/--adaptive)
#
# Her boyut için: TRIALS kadar rastgele dizi üretir, push_swap'ı çalıştırır,
# checker_linux ile doğrular, operasyon sayısını (--bench ile) ölçer.
# Sonunda ortalama/min/max basar ve (100/500 için) subject'in
# pass/good/excellent eşikleriyle karşılaştırır.

SIZES=()
TRIALS=20
STRATEGY=""

while [ $# -gt 0 ]; do
	case "$1" in
	-t)
		TRIALS="$2"
		shift 2
		;;
	-s)
		STRATEGY="$2"
		shift 2
		;;
	-h | --help)
		grep '^#' "$0" | sed 's/^#//'
		exit 0
		;;
	*)
		SIZES+=("$1")
		shift
		;;
	esac
done

[ ${#SIZES[@]} -eq 0 ] && SIZES=(100 500)

cd "$(dirname "$0")" || exit 1

echo "Derleniyor..."
make -s
if [ ! -x ./push_swap ]; then
	echo "push_swap derlenemedi, duruyorum."
	exit 1
fi

# checker_linux izinsiz gelebiliyor, kontrol et
[ -x ./checker_linux ] || chmod +x ./checker_linux

tier_label() {
	local n=$1 ops=$2
	if [ "$n" = "100" ]; then
		if [ "$ops" -lt 700 ]; then echo "EXCELLENT"
		elif [ "$ops" -lt 1500 ]; then echo "good"
		elif [ "$ops" -lt 2000 ]; then echo "pass"
		else echo "FAIL (limit asildi)"; fi
	elif [ "$n" = "500" ]; then
		if [ "$ops" -lt 5500 ]; then echo "EXCELLENT"
		elif [ "$ops" -lt 8000 ]; then echo "good"
		elif [ "$ops" -lt 12000 ]; then echo "pass"
		else echo "FAIL (limit asildi)"; fi
	else
		echo "-"
	fi
}

overall_fail=0

for n in "${SIZES[@]}"; do
	echo ""
	echo "== n=$n, $TRIALS deneme, strateji: ${STRATEGY:-adaptive} =="

	total_ops=0
	min_ops=999999999
	max_ops=0
	fails=0
	total_ms=0

	for i in $(seq 1 "$TRIALS"); do
		ARG=$(seq -5000 5000 | shuf -n "$n" | tr '\n' ' ')

		start=$(date +%s%N)
		./push_swap $STRATEGY --bench $ARG >/tmp/speed_test_ops.txt 2>/tmp/speed_test_bench.txt
		end=$(date +%s%N)
		ms=$(((end - start) / 1000000))

		result=$(./checker_linux $ARG </tmp/speed_test_ops.txt)
		ops=$(grep '^operations:' /tmp/speed_test_bench.txt | grep -o '[0-9]*')
		[ -z "$ops" ] && ops=0

		total_ops=$((total_ops + ops))
		total_ms=$((total_ms + ms))
		[ "$ops" -lt "$min_ops" ] && min_ops=$ops
		[ "$ops" -gt "$max_ops" ] && max_ops=$ops

		if [ "$result" != "OK" ]; then
			echo "  [$i] KO !! -> ARG: $ARG"
			fails=$((fails + 1))
		fi
	done

	avg_ops=$((total_ops / TRIALS))
	avg_ms=$((total_ms / TRIALS))

	echo "  ortalama op : $avg_ops   (min $min_ops / max $max_ops)"
	echo "  ortalama sure: ${avg_ms}ms"
	echo "  checker     : $((TRIALS - fails))/$TRIALS OK"
	echo "  seviye      : $(tier_label "$n" "$avg_ops")"

	if [ "$fails" -gt 0 ]; then
		overall_fail=1
	fi
done

echo ""
if [ "$overall_fail" -eq 0 ]; then
	echo "Hepsi checker'dan gecti."
else
	echo "UYARI: bazi denemeler checker'dan KO donuyor, yukariya bak."
fi

exit "$overall_fail"
