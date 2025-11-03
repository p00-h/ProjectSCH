
#include "AI/BTTask_PlayDiscoveryAnim.h"
#include "AI/BossDemoCharacter.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "AIController.h"
#include "Animation/AnimInstance.h"

UBTTask_PlayDiscoveryAnim::UBTTask_PlayDiscoveryAnim()
{
	NodeName = TEXT("Play Discovery Animation");

	// 이 Task가 Latent Action을 사용하고, 
	// AbortTask 및 OnTaskFinished 콜백을 수신함을 알림
	bNotifyTaskFinished = true;
	MyOwnerComp = nullptr;
	AnimInstance = nullptr;
}

EBTNodeResult::Type UBTTask_PlayDiscoveryAnim::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	// OwnerComp를 저장해 둠 (콜백 함수에서 사용)
	MyOwnerComp = &OwnerComp;

	AAIController* AIController = OwnerComp.GetAIOwner();
	if (!AIController) return EBTNodeResult::Failed;

	ABossDemoCharacter* Boss = Cast<ABossDemoCharacter>(AIController->GetPawn());
	if (!Boss) return EBTNodeResult::Failed;

	UBlackboardComponent* Blackboard = OwnerComp.GetBlackboardComponent();
	if (!Blackboard) return EBTNodeResult::Failed;

	AActor* TargetActor = Cast<AActor>(Blackboard->GetValueAsObject(TEXT("TargetActor")));
	if (TargetActor)
	{
		// 플레이어 방향 바라보도록 회전
		FVector ToTarget = (TargetActor->GetActorLocation() - Boss->GetActorLocation()).GetSafeNormal();
		FRotator LookAtRotation(0.f, ToTarget.Rotation().Yaw, 0.f);
		Boss->SetActorRotation(LookAtRotation);
	}

	AnimInstance = Boss->GetMesh()->GetAnimInstance();
	if (!AnimInstance) return EBTNodeResult::Failed;

	if (!DiscoveryMontage) return EBTNodeResult::Failed;

	// 종료 델리게이트 바인딩
	AnimInstance->OnMontageEnded.RemoveDynamic(this, &UBTTask_PlayDiscoveryAnim::OnMontageEnded); // 중복 방지
	AnimInstance->OnMontageEnded.AddDynamic(this, &UBTTask_PlayDiscoveryAnim::OnMontageEnded); // 델리게이트 바인딩

	AnimInstance->Montage_Play(DiscoveryMontage, 1.0f);

	UE_LOG(LogTemp, Log, TEXT("[PlayDiscoveryAnim] Montage Started"));

	return EBTNodeResult::InProgress; // 몽타주 종료까지 대기 상태
}

void UBTTask_PlayDiscoveryAnim::OnMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	if (!MyOwnerComp) return;

	if (AnimInstance)
	{
		// 델리게이트 중복 방지 해제
		AnimInstance->OnMontageEnded.RemoveDynamic(this, &UBTTask_PlayDiscoveryAnim::OnMontageEnded);
	}

	UBlackboardComponent* Blackboard = MyOwnerComp->GetBlackboardComponent();
	if (Blackboard)
	{
		//  상태 플래그 전환
		Blackboard->SetValueAsBool(TEXT("bDoDiscoveryAnim"), false);
		Blackboard->SetValueAsBool(TEXT("CanSeeTarget"), true);

		UE_LOG(LogTemp, Log, TEXT("[PlayDiscoveryAnim] Montage Ended (Interrupted: %s) → bDoDiscoveryAnim=false, CanSeeTarget=true"), bInterrupted ? TEXT("True") : TEXT("False"));
	}

	// 태스크 종료
	FinishLatentTask(*MyOwnerComp, EBTNodeResult::Succeeded);

	// 정리
	MyOwnerComp = nullptr;
	AnimInstance = nullptr;
}

void UBTTask_PlayDiscoveryAnim::OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTNodeResult::Type TaskResult)
{
	if (AnimInstance && DiscoveryMontage)
	{
		// 중간에 Abort된 경우에도 안전하게 종료
		AnimInstance->Montage_Stop(0.2f, DiscoveryMontage);
	}

	// 정리
	AnimInstance = nullptr;
	MyOwnerComp = nullptr;
}
