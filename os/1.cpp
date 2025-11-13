create(){
	echo "enter name"
	read name
	touch $name
	echo "file created "
}

insert(){
	echo "enter file name "
	read ab
	echo "enter name"
	read name 
	echo "enter phone"
	read phone
	echo "enter address "
	read address
	
	echo "$name|$phone|$address" >> $ab
}

view(){
	echo "enter file name "
	read ab
	cat $ab
}

modify(){
	echo "enter file name "
	read ab
	echo "enter name of the log entry "
	read name 
	res=`cat $ab | grep $name | wc -w`
	if [ $res -gt 0 ]
	then 
		echo "enter new phone "
		read phone 
		echo "new address"
		read address
		old=$(grep "$name" "$ab")
		new="$name|$phone|$address"
		sed -i s/"$old"/"$new"/g $ab
		echo "modified"
	else
		echo "record not found"
	fi
	echo ""
}

delete(){
	echo "enter file name "
	read ab
	echo "enter name of the log entry "
	read name 
	res=`cat $ab | grep $name | wc -w`
	if [ $res -gt 0 ]
	then 
		old=$(grep "$name" "$ab")
		sed -i s/"$old"//g $ab
		echo "deleted"
	else
		echo "record not found"
	fi
	echo ""
}

while [ true ]
do
	echo "menu"
	echo "1.create"
	echo "2.insert"
	echo "3.view"
	echo "4.modify"
	echo "5.delete"
	echo "6.exit"
	read inp
	case $inp in 
		1)create ;;
		2)insert ;;
		3)view ;;
		4)modify ;;
		5)delete ;;
		6)exit 0;;
	esac
done
